#include "DisplayController.hpp"

#include "words/Word16.hpp"


const Word16Field DisplayController::LOW_RES        = Word16Field(15, 1);
const Word16Field DisplayController::WHITE_ON_BLACK = Word16Field(14, 1);

DisplayController::DisplayController(Scheduler* scheduler, PriorityEncoder* wakeups) :
  _scheduler(scheduler),
  _wakeups(wakeups),
  _verticalBlankScanline(),
  _verticalBlankPulse(),
  _horizontalBlank(),
  _horizontalSync(),
  _wordTime(),
  _fifo(),
  _frameBuffer(),
  _evenField(false),
  _blankScanlines(0),
  _scanline(0),
  _word(0),
  _dwtBlock(true),
  _dhtBlock(false),
  _curtBlock(false),
  _lowRes(false),
  _whiteOnBlack(false),
  _modeLoaded(false),
  _lowResLoaded(false),
  _whiteOnBlackLoaded(false),
  _xpregLoaded(false),
  _xpreg(0),
  _cursorX(0),
  _csrLoaded(false),
  _csr(0),
  _cursor(0),
  _noMRTWakeupObserver(),
  _mrtWakeupObserver(&_noMRTWakeupObserver)
{
}

void DisplayController::reset() {
  _verticalBlankScanline.connect(this);
  _verticalBlankPulse.connect(this);
  _horizontalBlank.connect(this);
  _horizontalSync.connect(this);
  _wordTime.connect(this);
  checkDWTWakeup();
  _scheduler->schedule(&_verticalBlankScanline, VERTICAL_BLANK_NANOSECONDS);
}

void DisplayController::connectMRTWakeupObserver(MRTWakeupObserver* observer) {
  _mrtWakeupObserver = observer;
}

void DisplayController::addEventsTo(ScheduledEvents* events) {
  events->add(&_verticalBlankScanline);
  events->add(&_verticalBlankPulse);
  events->add(&_horizontalSync);
  events->add(&_horizontalBlank);
  events->add(&_wordTime);
}

const FrameBuffer& DisplayController::frameBuffer() const {
  return _frameBuffer;
}

bool DisplayController::evenfield() const {
  return _evenField;
}

void DisplayController::loadDDR(unsigned short bus) {
  _fifo.load(bus);
  checkDWTWakeup();
}

void DisplayController::setmode(unsigned short bus) {
  _lowResLoaded       = LOW_RES.isSetIn(bus);
  _whiteOnBlackLoaded = WHITE_ON_BLACK.isSetIn(bus);
  _modeLoaded         = true;
}

void DisplayController::loadXPREG(unsigned short bus) {
  if (!_xpregLoaded) {
    _xpregLoaded = true;
    _xpreg       = bus;
  }
}

void DisplayController::loadCSR(unsigned short bus) {
  if (!_csrLoaded) {
    _csrLoaded = true;
    _csr       = bus;
  }
}

void DisplayController::blockDWT() {
  _dwtBlock = true;
  checkDWTWakeup();
  if (!_dhtBlock) {
    _wakeups->assertWakeup(Task::DHT);
  }
}

void DisplayController::blockDHT() {
  _wakeups->removeWakeup(Task::DHT);
  _dhtBlock = true;
  checkDWTWakeup();
}

void DisplayController::blockCURT() {
  _wakeups->removeWakeup(Task::CURT);
  _curtBlock = true;
}

void DisplayController::removeWakeup(Task task) {
  _wakeups->removeWakeup(task);
}

void DisplayController::checkDWTWakeup() {
  if (!_fifo.isFull() && !_dhtBlock && !_dwtBlock) {
    _wakeups->assertWakeup(Task::DWT);
  } else {
    _wakeups->removeWakeup(Task::DWT);
  }
}

void DisplayController::startHorizontalSync(long long skew) {
  _scheduler->schedule(&_horizontalSync, HSYNC_END_NANOSECONDS - skew);
}

void DisplayController::horizontalSyncEnd() {
  _wakeups->assertWakeup(Task::MRT);
  _mrtWakeupObserver->mrtWakeup();
}

void DisplayController::wakeCURT() {
  if (!_curtBlock) {
    _wakeups->assertWakeup(Task::CURT);
  }
}

void DisplayController::verticalBlankScanline(long long skew) {
  _blankScanlines++;
  startHorizontalSync(skew);
  wakeCURT();
  latchMode();
  latchCursor();
  if (_blankScanlines >= (_evenField ? EVEN_FIELD_BLANK_SCANLINES : ODD_FIELD_BLANK_SCANLINES)) {
    endVerticalBlank(skew);
  } else {
    _scheduler->schedule(&_verticalBlankScanline, SCANLINE_NANOSECONDS - skew);
  }
}

void DisplayController::endVerticalBlank(long long skew) {
  _fifo.clear();
  _dwtBlock = false;
  checkDWTWakeup();
  _scheduler->schedule(&_horizontalBlank, HORIZONTAL_BLANK_NANOSECONDS - skew);
}

void DisplayController::horizontalBlankEnd() {
  _word = 0;
  latchCursor();
  _scheduler->schedule(&_wordTime, wordNanoseconds());
}

void DisplayController::latchCursor() {
  if (_csrLoaded) {
    _cursor    = _csr;
    _csrLoaded = false;
  }
  if (_xpregLoaded) {
    _cursorX     = Word16::complement(_xpreg);
    _xpregLoaded = false;
  }
}

void DisplayController::wordTime(long long skew) {
  if (_fifo.isEmpty()) {
    show(0);
  } else {
    show(_fifo.take());
    checkDWTWakeup();
  }
  _word++;
  if (_word >= scanlineWords()) {
    endScanline(skew);
  } else {
    _scheduler->schedule(&_wordTime, wordNanoseconds() - skew);
  }
}

void DisplayController::show(unsigned short data) {
  const unsigned short black = _whiteOnBlack ? Word16::complement(data) : data;
  if (_lowRes) {
    _frameBuffer.drawLowResWord(_scanline, _word, black);
  } else {
    _frameBuffer.drawWord(_scanline, _word, black);
  }
}

void DisplayController::endScanline(long long skew) {
  if (_cursorX < FrameBuffer::WIDTH) {
    _frameBuffer.drawCursor(_scanline, _cursorX, _cursor, _whiteOnBlack);
  }
  _scanline += FIELD_SCANLINE_STEP;
  startHorizontalSync(skew);
  wakeCURT();
  if (_scanline >= FrameBuffer::HEIGHT) {
    startField(skew);
    return;
  }
  _scheduler->schedule(&_horizontalBlank, HORIZONTAL_BLANK_NANOSECONDS - skew);
  _dwtBlock = false;
  _fifo.clear();
  checkDWTWakeup();
  latchMode();
}

void DisplayController::latchMode() {
  if (_modeLoaded) {
    _lowRes       = _lowResLoaded;
    _whiteOnBlack = _whiteOnBlackLoaded;
    _modeLoaded   = false;
  }
}

void DisplayController::startField(long long skew) {
  _evenField = !_evenField;
  _scheduler->schedule(&_verticalBlankPulse, VBLANK_START_NANOSECONDS - skew);
  _wakeups->removeWakeup(Task::DWT);
  _scanline       = _evenField ? 0 : 1;
  _blankScanlines = 0;
  _fifo.clear();
  _scheduler->schedule(&_verticalBlankScanline, SCANLINE_NANOSECONDS - skew);
}

void DisplayController::verticalBlankPulse() {
  _wakeups->assertWakeup(Task::DVT);
  _wakeups->assertWakeup(Task::DHT);
  _dhtBlock = false;
  if (_curtBlock) {
    _curtBlock = false;
    wakeCURT();
  }
}

int DisplayController::scanlineWords() const {
  return _lowRes ? FrameBuffer::SCANLINE_WORDS / LOW_RES_WORD_TIMES : FrameBuffer::SCANLINE_WORDS;
}

long long DisplayController::wordNanoseconds() const {
  return _lowRes ? LOW_RES_WORD_TIMES * WORD_NANOSECONDS : WORD_NANOSECONDS;
}

void DisplayController::saveTo(SnapshotWriter* writer) const {
  _fifo.saveTo(writer);
  _frameBuffer.saveTo(writer);
  writer->writeBool(_evenField);
  writer->writeInt(_blankScanlines);
  writer->writeInt(_scanline);
  writer->writeInt(_word);
  writer->writeBool(_dwtBlock);
  writer->writeBool(_dhtBlock);
  writer->writeBool(_curtBlock);
  writer->writeBool(_lowRes);
  writer->writeBool(_whiteOnBlack);
  writer->writeBool(_modeLoaded);
  writer->writeBool(_lowResLoaded);
  writer->writeBool(_whiteOnBlackLoaded);
  writer->writeBool(_xpregLoaded);
  writer->writeWord(_xpreg);
  writer->writeInt(_cursorX);
  writer->writeBool(_csrLoaded);
  writer->writeWord(_csr);
  writer->writeWord(_cursor);
}

void DisplayController::restoreFrom(SnapshotReader* reader) {
  _fifo.restoreFrom(reader);
  _frameBuffer.restoreFrom(reader);
  _evenField          = reader->readBool();
  _blankScanlines     = reader->readInt();
  _scanline           = reader->readInt();
  _word               = reader->readInt();
  _dwtBlock           = reader->readBool();
  _dhtBlock           = reader->readBool();
  _curtBlock          = reader->readBool();
  _lowRes             = reader->readBool();
  _whiteOnBlack       = reader->readBool();
  _modeLoaded         = reader->readBool();
  _lowResLoaded       = reader->readBool();
  _whiteOnBlackLoaded = reader->readBool();
  _xpregLoaded        = reader->readBool();
  _xpreg              = reader->readWord();
  _cursorX            = reader->readInt();
  _csrLoaded          = reader->readBool();
  _csr                = reader->readWord();
  _cursor             = reader->readWord();
}
