#include "DisplayController.hpp"

#include "timing/AltoTiming.hpp"
#include "words/Word16.hpp"


const Word16Field DisplayController::LOW_RES        = Word16Field(15, 1);
const Word16Field DisplayController::WHITE_ON_BLACK = Word16Field(14, 1);
const Word16Field DisplayController::XPREG          = Word16Field(0, 10);

DisplayController::DisplayController(Scheduler* scheduler, PriorityEncoder* wakeups) :
  _scheduler(scheduler),
  _wakeups(wakeups),
  _verticalBlankScanline(),
  _scanlineEnd(),
  _verticalBlankPulse(),
  _verticalBlankEnd(),
  _evenFieldFlip(),
  _dwtWakeupClock(),
  _curtWakeupClock(),
  _intermediateBufferLoad(),
  _horizontalBlank(),
  _horizontalSync(),
  _wordTime(),
  _fifo(),
  _intermediateBuffer(0),
  _intermediateBufferFull(false),
  _ddrCycle(-1),
  _frameBuffer(),
  _evenField(false),
  _verticalBlank(true),
  _blankScanlines(0),
  _scanline(ODD_FIELD_FIRST_SCANLINE),
  _word(0),
  _dwtBlock(true),
  _dhtBlock(false),
  _curtWakeup(false),
  _curtBlock(false),
  _lowRes(false),
  _whiteOnBlack(false),
  _modeLoaded(false),
  _lowResLoaded(false),
  _whiteOnBlackLoaded(false),
  _cursorX(0),
  _cursor(0),
  _noMRTWakeupObserver(),
  _mrtWakeupObserver(&_noMRTWakeupObserver)
{
}

void DisplayController::reset() {
  _verticalBlankScanline.connect(this);
  _scanlineEnd.connect(this);
  _verticalBlankPulse.connect(this);
  _verticalBlankEnd.connect(this);
  _evenFieldFlip.connect(this);
  _dwtWakeupClock.connect(this);
  _curtWakeupClock.connect(this);
  _intermediateBufferLoad.connect(this);
  _horizontalBlank.connect(this);
  _horizontalSync.connect(this);
  _wordTime.connect(this);
  checkDWTWakeup();
  _scheduler->schedule(&_verticalBlankScanline, VERTICAL_BLANK_NANOSECONDS);
}

void DisplayController::connectMRTWakeupObserver(MRTWakeupObserver* observer) {
  _mrtWakeupObserver = observer;
}

void DisplayController::registerEvents() {
  _scheduler->add("display vertical blank scanline", &_verticalBlankScanline);
  _scheduler->add("display VBLANKPULSE", &_verticalBlankPulse);
  _scheduler->add("display VBLANK' rise", &_verticalBlankEnd);
  _scheduler->add("display EVENFIELD", &_evenFieldFlip);
  _scheduler->add("display DWT wakeup clock", &_dwtWakeupClock);
  _scheduler->add("display CURT wakeup clock", &_curtWakeupClock);
  _scheduler->add("display HSYNC fall", &_horizontalSync);
  _scheduler->add("display HBLANK", &_horizontalBlank);
  _scheduler->add("display word time", &_wordTime);
  _scheduler->add("display CLRBUF", &_scanlineEnd);
  _scheduler->add("display LOADIB", &_intermediateBufferLoad);
}

const FrameBuffer& DisplayController::frameBuffer() const {
  return _frameBuffer;
}

bool DisplayController::evenfield() const {
  return _evenField;
}

void DisplayController::loadDDR(unsigned short bus) {
  _fifo.load(bus);
  _ddrCycle = _scheduler->cycles();
  unloadAtDCARC();
  checkDWTWakeup();
}

void DisplayController::unloadAtDCARC() {
  _scheduler->reschedule(&_intermediateBufferLoad, 0);
}

bool DisplayController::hadDDR() const {
  return _ddrCycle == _scheduler->cycles() - 1;
}

void DisplayController::loadIntermediateBuffer() {
  if (_intermediateBufferFull || _fifo.isEmpty()) {
    return;
  }
  if (hadDDR()) {
    _scheduler->reschedule(&_intermediateBufferLoad, AltoTiming::NOMINAL_CYCLE_NANOSECONDS);
    return;
  }
  _intermediateBuffer     = _fifo.take();
  _intermediateBufferFull = true;
  checkDWTWakeup();
}

void DisplayController::setmode(unsigned short bus) {
  _lowResLoaded       = LOW_RES.isSetIn(bus);
  _whiteOnBlackLoaded = WHITE_ON_BLACK.isSetIn(bus);
  _modeLoaded         = true;
}

void DisplayController::loadXPREG(unsigned short bus) {
  _cursorX = XPREG.extractFrom(Word16::complement(bus));
}

void DisplayController::loadCSR(unsigned short bus) {
  _cursor = bus;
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
  _curtBlock = true;
  checkCURTWakeup();
}

void DisplayController::removeWakeup(Task task) {
  _wakeups->removeWakeup(task);
}

void DisplayController::runCURT() {
  _curtWakeup = false;
  checkCURTWakeup();
}

void DisplayController::checkDWTWakeup() {
  _scheduler->reschedule(&_dwtWakeupClock, 0);
}

bool DisplayController::wantsDWTWakeup() const {
  return !_fifo.isFull() && !_dhtBlock && !_dwtBlock && !_verticalBlank;
}

void DisplayController::clockDWTWakeup() {
  if (wantsDWTWakeup()) {
    _wakeups->assertWakeup(Task::DWT);
  } else {
    _wakeups->removeWakeup(Task::DWT);
  }
}

void DisplayController::clearBuffer() {
  _dwtBlock               = false;
  _intermediateBufferFull = false;
  _fifo.clear();
  checkDWTWakeup();
}

void DisplayController::startHorizontalSync(long long skew) {
  _scheduler->schedule(&_horizontalSync, HSYNC_END_NANOSECONDS - skew);
}

void DisplayController::horizontalSyncEnd() {
  _wakeups->assertWakeup(Task::MRT);
  _mrtWakeupObserver->mrtWakeup();
}

void DisplayController::wakeCURT() {
  _curtWakeup = true;
  checkCURTWakeup();
}

void DisplayController::checkCURTWakeup() {
  _scheduler->reschedule(&_curtWakeupClock, 0);
}

void DisplayController::clockCURTWakeup() {
  if (_curtWakeup && !_curtBlock) {
    _wakeups->assertWakeup(Task::CURT);
  } else {
    _wakeups->removeWakeup(Task::CURT);
  }
}

void DisplayController::verticalBlankScanline(long long skew) {
  _blankScanlines++;
  startHorizontalSync(skew);
  wakeCURT();
  clearBuffer();
  latchMode();
  if (_blankScanlines >= (_evenField ? EVEN_FIELD_BLANK_SCANLINES : ODD_FIELD_BLANK_SCANLINES)) {
    endVerticalBlank(skew);
  } else {
    _scheduler->schedule(&_verticalBlankScanline, SCANLINE_NANOSECONDS - skew);
  }
}

void DisplayController::endVerticalBlank(long long skew) {
  _scheduler->schedule(&_verticalBlankEnd, VBLANK_END_NANOSECONDS - skew);
  _scheduler->schedule(&_horizontalBlank, HORIZONTAL_BLANK_NANOSECONDS - skew);
  _scheduler->schedule(&_scanlineEnd, SCANLINE_NANOSECONDS - skew);
}

void DisplayController::verticalBlankEnd() {
  _verticalBlank = false;
  checkDWTWakeup();
}

void DisplayController::horizontalBlankEnd(long long skew) {
  _word = 0;
  if (_scanline + FIELD_SCANLINE_STEP >= FrameBuffer::HEIGHT) {
    _scheduler->schedule(&_evenFieldFlip, EVENFIELD_NANOSECONDS - skew);
  }
  _scheduler->schedule(&_wordTime, wordNanoseconds() / BITS_PER_WORD - skew);
}

void DisplayController::wordTime(long long skew) {
  if (_intermediateBufferFull) {
    show(_intermediateBuffer);
    _intermediateBufferFull = false;
    unloadAtDCARC();
  } else {
    show(0);
  }
  _word++;
  if (_word < scanlineWords()) {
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

void DisplayController::scanlineEnd(long long skew) {
  if (_cursorX < FrameBuffer::WIDTH) {
    _frameBuffer.drawCursor(_scanline, _cursorX, _cursor, _whiteOnBlack);
  }
  _scanline += FIELD_SCANLINE_STEP;
  startHorizontalSync(skew);
  wakeCURT();
  clearBuffer();
  if (_scanline >= FrameBuffer::HEIGHT) {
    startField(skew);
    return;
  }
  _scheduler->schedule(&_horizontalBlank, HORIZONTAL_BLANK_NANOSECONDS - skew);
  _scheduler->schedule(&_scanlineEnd, SCANLINE_NANOSECONDS - skew);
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
  _scheduler->schedule(&_verticalBlankPulse, VBLANK_START_NANOSECONDS - skew);
  _scanline       = _evenField ? EVEN_FIELD_FIRST_SCANLINE : ODD_FIELD_FIRST_SCANLINE;
  _blankScanlines = 0;
  _scheduler->schedule(&_verticalBlankScanline, SCANLINE_NANOSECONDS - skew);
}

void DisplayController::verticalBlankPulse() {
  _verticalBlank = true;
  checkDWTWakeup();
  _wakeups->assertWakeup(Task::DVT);
  _wakeups->assertWakeup(Task::DHT);
  _dhtBlock = false;
  if (_curtBlock) {
    _curtBlock = false;
    checkCURTWakeup();
  }
}

void DisplayController::flipEvenField() {
  _evenField = !_evenField;
}

int DisplayController::scanlineWords() const {
  return _lowRes ? FrameBuffer::SCANLINE_WORDS / LOW_RES_WORD_TIMES : FrameBuffer::SCANLINE_WORDS;
}

long long DisplayController::wordNanoseconds() const {
  return _lowRes ? LOW_RES_WORD_TIMES * WORD_NANOSECONDS : WORD_NANOSECONDS;
}

void DisplayController::saveTo(SnapshotWriter* writer) const {
  writer->openSection("FIFO");
  _fifo.saveTo(writer);
  writer->closeSection();
  writer->writeWord("intermediateBuffer", _intermediateBuffer);
  writer->writeBool("intermediateBufferFull", _intermediateBufferFull);
  writer->writeLong("ddrCycle", _ddrCycle);
  writer->openSection("frame buffer");
  _frameBuffer.saveTo(writer);
  writer->closeSection();
  writer->writeBool("EVENFIELD", _evenField);
  writer->writeBool("VBLANK", _verticalBlank);
  writer->writeInt("blankScanlines", _blankScanlines);
  writer->writeInt("scanline", _scanline);
  writer->writeInt("word", _word);
  writer->writeBool("dwtBlock", _dwtBlock);
  writer->writeBool("dhtBlock", _dhtBlock);
  writer->writeBool("curtWakeup", _curtWakeup);
  writer->writeBool("curtBlock", _curtBlock);
  writer->writeBool("lowRes", _lowRes);
  writer->writeBool("whiteOnBlack", _whiteOnBlack);
  writer->writeBool("modeLoaded", _modeLoaded);
  writer->writeBool("lowResLoaded", _lowResLoaded);
  writer->writeBool("whiteOnBlackLoaded", _whiteOnBlackLoaded);
  writer->writeInt("cursorX", _cursorX);
  writer->writeWord("cursor", _cursor);
}

void DisplayController::restoreFrom(SnapshotReader* reader) {
  reader->openSection("FIFO");
  _fifo.restoreFrom(reader);
  reader->closeSection();
  _intermediateBuffer     = reader->readWord("intermediateBuffer", _intermediateBuffer);
  _intermediateBufferFull = reader->readBool("intermediateBufferFull", _intermediateBufferFull);
  _ddrCycle               = reader->readLong("ddrCycle", _ddrCycle);
  reader->openSection("frame buffer");
  _frameBuffer.restoreFrom(reader);
  reader->closeSection();
  _evenField          = reader->readBool("EVENFIELD", _evenField);
  _verticalBlank      = reader->readBool("VBLANK", _verticalBlank);
  _blankScanlines     = reader->readInt("blankScanlines", _blankScanlines);
  _scanline           = reader->readInt("scanline", _scanline);
  _word               = reader->readInt("word", _word);
  _dwtBlock           = reader->readBool("dwtBlock", _dwtBlock);
  _dhtBlock           = reader->readBool("dhtBlock", _dhtBlock);
  _curtWakeup         = reader->readBool("curtWakeup", _curtWakeup);
  _curtBlock          = reader->readBool("curtBlock", _curtBlock);
  _lowRes             = reader->readBool("lowRes", _lowRes);
  _whiteOnBlack       = reader->readBool("whiteOnBlack", _whiteOnBlack);
  _modeLoaded         = reader->readBool("modeLoaded", _modeLoaded);
  _lowResLoaded       = reader->readBool("lowResLoaded", _lowResLoaded);
  _whiteOnBlackLoaded = reader->readBool("whiteOnBlackLoaded", _whiteOnBlackLoaded);
  _cursorX            = reader->readInt("cursorX", _cursorX);
  _cursor             = reader->readWord("cursor", _cursor);
}
