#include "OrbitController.hpp"

#include "microcode/Task.hpp"
#include "words/Word16.hpp"


OrbitController::OrbitController(Scheduler* scheduler, PriorityEncoder* wakeups, ROSInterface* ros) :
  _scheduler(scheduler),
  _wakeups(wakeups),
  _ros(ros),
  _refreshTimer(),
  _eip(),
  _run(false),
  _refresh(false),
  _iacs(false),
  _goAway(false),
  _slotTake(false),
  _statusAddress(0),
  _fa(0),
  _bufferA(),
  _bufferB(),
  _image(&_bufferA),
  _output(&_bufferB),
  _incon(false),
  _behind(false),
  _outputX(0),
  _outputWord(0),
  _rob(0),
  _x(0),
  _y(0),
  _height(0),
  _dbc(0),
  _width(0),
  _firstFontWord(false),
  _characterX(0),
  _characterY(0),
  _bitsMerged(0)
{
  for (int x = 0; x < BandBuffer::SCANLINES; x++) {
    _ink[x] = 0;
  }
}

void OrbitController::reset() {
  _refreshTimer.connect(this);
  _scheduler->schedule(&_refreshTimer, REFRESH_NANOSECONDS);
}

void OrbitController::refreshTimer(long long skew) {
  _refresh = true;
  _scheduler->schedule(&_refreshTimer, REFRESH_NANOSECONDS - skew);
  updateWakeup();
}

bool OrbitController::refresh() const {
  return _refresh;
}

void OrbitController::startf(unsigned short bus) {
  if ((bus & SOFTWARE_BOOT) != 0) {
    boot();
  }
  if ((bus & PRINTERS) != 0) {
    _run    = true;
    _iacs   = false;
    _goAway = false;
    updateWakeup();
  }
}

void OrbitController::block() {
  _run = false;
  updateWakeup();
}

void OrbitController::boot() {
  block();
}

void OrbitController::updateWakeup() {
  if (_run && (_refresh || !_goAway)) {
    _wakeups->assertWakeup(Task::ORBIT);
  } else {
    _wakeups->removeWakeup(Task::ORBIT);
  }
}

void OrbitController::control(unsigned short word) {
  if ((word & RESET) != 0) {
    resetOrbit();
  }
  if ((word & CLRFRESH) != 0) {
    _refresh = false;
  }
  if ((word & WHICH) == 0) {
    _statusAddress = (word >> AUX_SHIFT) & STATUS_ADDRESSES;
  } else {
    _fa = word >> AUX_SHIFT;
  }
  if ((word & SET_GOAWAY) != 0) {
    _goAway = true;
  }
  if ((word & CLR_BEHIND) != 0) {
    _behind = false;
  }
  if ((word & ESS) != 0) {
    _slotTake = (word & SLOTTAKE) != 0;
  }
  updateWakeup();
}

void OrbitController::resetOrbit() {
  _iacs       = false;
  _goAway     = false;
  _slotTake   = false;
  _fa         = 0;
  _image      = &_bufferA;
  _output     = &_bufferB;
  _incon      = false;
  _outputX    = 0;
  _outputWord = 0;
  _dbc        = 0;
  _bitsMerged = 0;
}

unsigned short OrbitController::status() const {
  return Word16::fromInt((_behind ? BEHIND : 0) | STABLE_ROS | (_incon ? INCON : 0) | _ros->statusNibble(_statusAddress));
}

void OrbitController::xy(unsigned short word) {
  _x = word >> XY_X_SHIFT;
  _y = word & TWELVE_BITS;
}

void OrbitController::height(unsigned short word) {
  _height = BandBuffer::SCANLINE_BITS - (word & TWELVE_BITS);
}

void OrbitController::dbcWidthSet(unsigned short word) {
  _dbc           = word >> DBC_SHIFT;
  _width         = word & TWELVE_BITS;
  _iacs          = true;
  _firstFontWord = true;
  _characterX    = _x;
  _characterY    = _y;
  _bitsMerged    = 0;
}

void OrbitController::fontData(unsigned short word) {
  int bit = BandBuffer::WORD_BITS - 1 - (_firstFontWord ? _dbc : 0);
  _firstFontWord = false;
  while (_iacs && bit >= 0) {
    merge(((word >> bit) & 1) != 0);
    bit--;
  }
}

void OrbitController::merge(bool sourceBit) {
  if (sourceBit && _characterY < BandBuffer::SCANLINE_BITS) {
    _image->setBit(_characterX, _characterY, inkBit(_characterX, _characterY));
  }
  _characterY++;
  _bitsMerged++;
  if (_characterY == _y + _height) {
    _characterY = _y;
    _characterX++;
    _width--;
    _iacs = _characterX < BandBuffer::SCANLINES && _width >= 0;
  }
}

bool OrbitController::inkBit(int x, int y) const {
  return ((_ink[x] >> (BandBuffer::WORD_BITS - 1 - y % BandBuffer::WORD_BITS)) & 1) != 0;
}

void OrbitController::ink(unsigned short word) {
  _ink[_x] = word;
}

bool OrbitController::iacs() const {
  return _iacs;
}

EIPInterface* OrbitController::eip() {
  _eip.connect(this);
  return &_eip;
}

bool OrbitController::slotTake() const {
  return _slotTake;
}

int OrbitController::fa() const {
  return _fa;
}

unsigned short OrbitController::outputData() {
  const unsigned short word = _rob;
  _rob = _output->readAndClear(_outputX, _outputWord);
  _outputWord++;
  if (_outputWord == BandBuffer::SCANLINE_WORDS) {
    nextScanLine();
  }
  return word;
}

void OrbitController::connectROS(ROSInterface* ros) {
  _ros = ros;
}

void OrbitController::rosCommand(unsigned short word) {
  _ros->command(word);
}

void OrbitController::nextScanLine() {
  _outputWord = _fa;
  _outputX++;
  if (_outputX == BandBuffer::SCANLINES) {
    switchBuffers();
  }
}

void OrbitController::switchBuffers() {
  BandBuffer* const image = _image;
  _image   = _output;
  _output  = image;
  _outputX = 0;
  _incon   = !_incon;
  _behind  = _behind || !_goAway;
  _goAway  = false;
  updateWakeup();
}

unsigned short OrbitController::deltaWC() const {
  return Word16::fromInt((_dbc + _bitsMerged) / BandBuffer::WORD_BITS);
}

unsigned short OrbitController::dbcWidthRead() const {
  return Word16::fromInt(((_dbc + _bitsMerged) % BandBuffer::WORD_BITS) << DBC_SHIFT | (_width & TWELVE_BITS));
}

void OrbitController::addEventsTo(ScheduledEvents* events) {
  events->add("Orbit refresh timer", &_refreshTimer);
}

void OrbitController::saveTo(SnapshotWriter* writer) const {
  writer->writeBool("RUN", _run);
  writer->writeBool("REFRESH", _refresh);
  writer->writeBool("IACS", _iacs);
  writer->writeBool("GOAWAY", _goAway);
  writer->writeBool("SLOTTAKE", _slotTake);
  writer->writeInt("statusAddress", _statusAddress);
  writer->writeInt("FA", _fa);
  writer->openSection("band buffer A");
  _bufferA.saveTo(writer);
  writer->closeSection();
  writer->openSection("band buffer B");
  _bufferB.saveTo(writer);
  writer->closeSection();
  writer->writeBool("imagesInBufferB", _image == &_bufferB);
  writer->writeBool("INCON", _incon);
  writer->writeBool("BEHIND", _behind);
  writer->writeInt("outputX", _outputX);
  writer->writeInt("outputWord", _outputWord);
  writer->writeWord("ROB", _rob);
  writer->openBlock("INK");
  for (int x = 0; x < BandBuffer::SCANLINES; x++) {
    writer->appendWord(_ink[x]);
  }
  writer->closeBlock();
  writer->writeInt("x", _x);
  writer->writeInt("y", _y);
  writer->writeInt("height", _height);
  writer->writeInt("DBC", _dbc);
  writer->writeInt("width", _width);
  writer->writeBool("firstFontWord", _firstFontWord);
  writer->writeInt("characterX", _characterX);
  writer->writeInt("characterY", _characterY);
  writer->writeInt("bitsMerged", _bitsMerged);
}

void OrbitController::restoreFrom(SnapshotReader* reader) {
  _run           = reader->readBool("RUN", _run);
  _refresh       = reader->readBool("REFRESH", _refresh);
  _iacs          = reader->readBool("IACS", _iacs);
  _goAway        = reader->readBool("GOAWAY", _goAway);
  _slotTake      = reader->readBool("SLOTTAKE", _slotTake);
  _statusAddress = reader->readInt("statusAddress", _statusAddress);
  _fa            = reader->readInt("FA", _fa);
  reader->openSection("band buffer A");
  _bufferA.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("band buffer B");
  _bufferB.restoreFrom(reader);
  reader->closeSection();
  restoreBuffers(reader->readBool("imagesInBufferB", _image == &_bufferB));
  _incon      = reader->readBool("INCON", _incon);
  _behind     = reader->readBool("BEHIND", _behind);
  _outputX    = reader->readInt("outputX", _outputX);
  _outputWord = reader->readInt("outputWord", _outputWord);
  _rob        = reader->readWord("ROB", _rob);
  reader->openBlock("INK", BandBuffer::SCANLINES);
  for (int x = 0; x < BandBuffer::SCANLINES; x++) {
    _ink[x] = reader->nextWord(_ink[x]);
  }
  reader->closeBlock();
  _x             = reader->readInt("x", _x);
  _y             = reader->readInt("y", _y);
  _height        = reader->readInt("height", _height);
  _dbc           = reader->readInt("DBC", _dbc);
  _width         = reader->readInt("width", _width);
  _firstFontWord = reader->readBool("firstFontWord", _firstFontWord);
  _characterX    = reader->readInt("characterX", _characterX);
  _characterY    = reader->readInt("characterY", _characterY);
  _bitsMerged    = reader->readInt("bitsMerged", _bitsMerged);
  _refreshTimer.connect(this);
}

void OrbitController::restoreBuffers(bool imageIsB) {
  _image  = imageIsB ? &_bufferB : &_bufferA;
  _output = imageIsB ? &_bufferA : &_bufferB;
}
