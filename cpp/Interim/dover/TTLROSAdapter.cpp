#include "TTLROSAdapter.hpp"

#include "timing/AltoTiming.hpp"
#include "words/Conversions.hpp"
#include "words/Word16.hpp"


const Word16Field TTLROSAdapter::CODE        = Word16Field(12,  4);
const Word16Field TTLROSAdapter::ARGUMENT    = Word16Field( 0, 12);
const Word16Field TTLROSAdapter::BIT_SCALE   = Word16Field( 9,  3);
const Word16Field TTLROSAdapter::MOTOR_SCALE = Word16Field( 6,  3);

TTLROSAdapter::TTLROSAdapter(PrintingEngine* engine, Scheduler* scheduler, const ScanLineTiming* timing) :
  _engine(engine),
  _scheduler(scheduler),
  _timing(timing),
  _lineSync(),
  _noEIP(),
  _eip(&_noEIP),
  _noSheetObserver(),
  _sheetObserver(&_noSheetObserver),
  _lastCommand(0),
  _bufferUnderflow(false),
  _packetsOK(false),
  _scales(0),
  _bitClock(0),
  _motorSpeed(0),
  _lineSyncDelay(0),
  _pageSyncDelay(0),
  _videoGate(0),
  _scanLine(NO_PAGE_SYNC),
  _videoLine(NO_VIDEO),
  _lastData(0)
{
}

void TTLROSAdapter::reset() {
  connectEvents();
}

void TTLROSAdapter::connect(SheetObserver* sheetObserver) {
  _sheetObserver = sheetObserver;
}

bool TTLROSAdapter::isPrinting() const {
  return _engine->printMode();
}

void TTLROSAdapter::connectEvents() {
  _lineSync.connect(this);
}

void TTLROSAdapter::connect(EIPInterface* eip) {
  _eip = eip;
}

void TTLROSAdapter::command(unsigned short word) {
  const int argument = ARGUMENT.extractFrom(word);
  _lastCommand = word;
  switch (CODE.extractFrom(word)) {
    case BUFFER_RESET:
      _bufferUnderflow = false;
      _packetsOK       = true;
      break;
    case SET_SCALES:
      _scales = argument;
      break;
    case SET_BIT_CLOCK:
      _bitClock = argument;
      break;
    case SET_MOTOR_SPEED:
      _motorSpeed = argument;
      break;
    case SET_LINE_SYNC:
      _lineSyncDelay = argument;
      break;
    case SET_PAGE_SYNC:
      _pageSyncDelay = argument;
      break;
    case EXTERNAL_COMMAND_1:
      externalCommand1(argument);
      break;
    case SET_VIDEO_GATE:
      _videoGate = argument;
      break;
    default:
      break;
  }
}

unsigned short TTLROSAdapter::statusWord(int word) const {
  if (word >= FIRST_ENGINE_WORD) {
    return _engine->statusWord(word);
  }
  switch (word) {
    case ROS_WORD:
      return Word16::fromInt((sendVideo() ? SEND_VIDEO : 0) | (_engine->printMode() ? PRINT_MODE : 0));
    case COMMAND_WORD:
      return _lastCommand;
    case BIT_CLOCK_WORD:
      return Word16::fromInt(BIT_SCALE.extractFrom(Word16::fromInt(_scales)) << SCALE_STATUS_SHIFT | _bitClock);
    case MOTOR_SPEED_WORD:
      return Word16::fromInt(MOTOR_SCALE.extractFrom(Word16::fromInt(_scales)) << SCALE_STATUS_SHIFT | _motorSpeed);
    case LINE_SYNC_WORD:
      return Word16::fromInt(scaleBit(EXTEND_VIDEO, STATUS_BIT_2) | scaleBit(TEST_PAGE_SYNC, STATUS_BIT_3) | _lineSyncDelay);
    case PAGE_SYNC_WORD:
      return Word16::fromInt(scaleBit(COMMAND_LOCAL, STATUS_BIT_1) | scaleBit(COMMAND_BEAM_ON, STATUS_BIT_2) | scaleBit(TEST_MODE, STATUS_BIT_3) | _pageSyncDelay);
    case EXTERNAL_WORD:
      return Word16::fromInt((_bufferUnderflow ? BUFFER_UNDERFLOW : 0) | (_packetsOK ? PACKETS_OK : 0));
    case VIDEO_GATE_WORD:
      return Word16::fromInt(lineCount() << LINE_COUNT_SHIFT | _videoGate);
    default:
      return 0;
  }
}

int TTLROSAdapter::scaleBit(int scale, int statusBit) const {
  return (_scales & scale) != 0 ? statusBit : 0;
}

void TTLROSAdapter::externalCommand1(int argument) {
  const bool printing = _engine->printMode();
  _engine->externalCommand1(argument);
  if (!printing && _engine->printMode()) {
    scheduleLineSync();
  }
}

void TTLROSAdapter::lineSync() {
  if (_engine->scanLine()) {
    startEngineCycle();
  } else if (_scanLine != NO_PAGE_SYNC) {
    _scanLine++;
  }
  countVideoLine();
  if (sendVideo()) {
    video();
  }
  if (_engine->printMode()) {
    scheduleLineSync();
  } else {
    _scanLine  = NO_PAGE_SYNC;
    _videoLine = NO_VIDEO;
  }
}

void TTLROSAdapter::startEngineCycle() {
  _scanLine = 0;
  if (_engine->feedsSheet()) {
    _sheetObserver->sheetFed(_scheduler->cycles());
  }
}

void TTLROSAdapter::countVideoLine() {
  if (_scanLine == videoStart()) {
    _videoLine = 0;
    _engine->videoOn(_bitClock);
  } else if (_videoLine != NO_VIDEO) {
    _videoLine++;
  }
  if (_videoLine == videoGateLines()) {
    _videoLine = NO_VIDEO;
    _engine->videoOff();
  }
}

bool TTLROSAdapter::sendVideo() const {
  return _videoLine != NO_VIDEO;
}

int TTLROSAdapter::videoStart() const {
  return DOVER_I_LINES * (DELAY_BASE - _pageSyncDelay);
}

int TTLROSAdapter::videoGateLines() const {
  return DOVER_I_LINES * (DELAY_BASE - _videoGate);
}

void TTLROSAdapter::video() {
  for (int word = _eip->fa(); word < SCANLINE_WORDS; word++) {
    _engine->video(_videoLine, word, videoData());
  }
}

unsigned short TTLROSAdapter::videoData() {
  if (_eip->slotTake()) {
    _lastData = _eip->outputData();
  } else {
    _bufferUnderflow = true;
  }
  return _lastData;
}

void TTLROSAdapter::scheduleLineSync() {
  _scheduler->schedule(&_lineSync, _timing->scanLineNanoseconds());
}

int TTLROSAdapter::lineCount() const {
  return Conversions::lowIntOf((_scheduler->cycles() * AltoTiming::NOMINAL_CYCLE_NANOSECONDS / _timing->scanLineNanoseconds()) & LINE_COUNT);
}

void TTLROSAdapter::registerEvents() {
  _scheduler->add("ROS line sync", &_lineSync);
}

void TTLROSAdapter::saveTo(SnapshotWriter* writer) const {
  writer->writeWord("lastCommand", _lastCommand);
  writer->writeBool("bufferUnderflow", _bufferUnderflow);
  writer->writeBool("packetsOK", _packetsOK);
  writer->writeInt("scales", _scales);
  writer->writeInt("bitClock", _bitClock);
  writer->writeInt("motorSpeed", _motorSpeed);
  writer->writeInt("lineSyncDelay", _lineSyncDelay);
  writer->writeInt("pageSyncDelay", _pageSyncDelay);
  writer->writeInt("videoGate", _videoGate);
  writer->writeInt("scanLine", _scanLine);
  writer->writeInt("videoLine", _videoLine);
  writer->writeWord("lastData", _lastData);
}

void TTLROSAdapter::restoreFrom(SnapshotReader* reader) {
  _lastCommand     = reader->readWord("lastCommand", _lastCommand);
  _bufferUnderflow = reader->readBool("bufferUnderflow", _bufferUnderflow);
  _packetsOK       = reader->readBool("packetsOK", _packetsOK);
  _scales          = reader->readInt("scales", _scales);
  _bitClock        = reader->readInt("bitClock", _bitClock);
  _motorSpeed      = reader->readInt("motorSpeed", _motorSpeed);
  _lineSyncDelay   = reader->readInt("lineSyncDelay", _lineSyncDelay);
  _pageSyncDelay   = reader->readInt("pageSyncDelay", _pageSyncDelay);
  _videoGate       = reader->readInt("videoGate", _videoGate);
  _scanLine        = reader->readInt("scanLine", _scanLine);
  _videoLine       = reader->readInt("videoLine", _videoLine);
  _lastData        = reader->readWord("lastData", _lastData);
  connectEvents();
}
