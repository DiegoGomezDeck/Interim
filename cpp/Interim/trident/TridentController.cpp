#include "TridentController.hpp"

#include "disk/DiskRecord.hpp"
#include "microcode/Task.hpp"
#include "timing/AltoTiming.hpp"
#include "words/Octal.hpp"
#include "words/Word16.hpp"


TridentController::TridentController(Scheduler* scheduler, PriorityEncoder* wakeups) :
  _scheduler(scheduler),
  _wakeups(wakeups),
  _sectorPulse(),
  _output(),
  _outputWordTime(),
  _input(),
  _readWordTime(),
  _selectedDrive(0),
  _sector(0),
  _runEnable(false),
  _outputHeld(false),
  _waitingForSector(false),
  _waitingForEmpty(false),
  _reading(false),
  _readCounted(false),
  _readWords(0),
  _readIndex(0),
  _record(0),
  _comparedWords(0),
  _compareDone(false),
  _inputLate(false),
  _compareError(false),
  _writing(false),
  _writeCounted(false),
  _writeStarted(false),
  _writeWords(0),
  _writeIndex(0),
  _outputLate(false),
  _sectorOverflow(false)
{
  for (int drive = 0; drive < DRIVES; drive++) {
    _drives[drive] = new TridentDrive(scheduler);
  }
}

TridentController::~TridentController() {
  for (int drive = 0; drive < DRIVES; drive++) {
    delete _drives[drive];
  }
}

void TridentController::reset() {
  _selectedDrive = 0;
  _sector        = 0;
  _runEnable     = false;
  _sectorPulse.connect(this);
  _scheduler->schedule(&_sectorPulse, 0);
}

void TridentController::loadPack(int drive, DiskPack* pack) {
  _drives[drive]->loadPack(pack);
}

TridentDrive* TridentController::drive(int drive) {
  return _drives[drive];
}

void TridentController::selectDrive(int drive) {
  _selectedDrive = drive;
}

bool TridentController::isRunEnabled() const {
  return _runEnable;
}

void TridentController::startf(unsigned short bus) {
  if ((bus & (SOFTWARE_BOOT | RUN_ENABLE_OFF)) != 0) {
    stop();
  }
  if ((bus & RUN_ENABLE_ON) != 0) {
    _runEnable        = true;
    _waitingForSector = false;
    _wakeups->assertWakeup(Task::TRIDENT_OUTPUT);
  }
}

void TridentController::stop() {
  _runEnable       = false;
  _waitingForEmpty = false;
  _reading         = false;
  _readCounted     = false;
  _writing         = false;
  _writeCounted    = false;
  _writeStarted    = false;
  _output.clear();
  resetInputAndErrors();
  _wakeups->removeWakeup(Task::TRIDENT_OUTPUT);
  _wakeups->removeWakeup(Task::TRIDENT_INPUT);
}

void TridentController::sectorPulse(long long skew) {
  _scheduler->schedule(&_sectorPulse, AltoTiming::clockTime(SECTOR_NANOSECONDS) - skew);
  if (isNotOnline()) {
    return;
  }
  _sector = (_sector + 1) % SECTORS;
  _record = isTransferring() ? BEFORE_THE_HEADER : (int) DiskRecord::HEADER;
  if (_writing) {
    _sectorOverflow = true;
  }
  if (_runEnable && !isNotReady()) {
    _waitingForSector = false;
    _wakeups->assertWakeup(Task::TRIDENT_OUTPUT);
  }
  releaseOutput();
}

bool TridentController::isTransferring() const {
  return (_reading && _readCounted) || (_writing && _writeCounted);
}

bool TridentController::isInARecord() const {
  return _record >= (int) DiskRecord::HEADER && _record <= (int) DiskRecord::DATA;
}

bool TridentController::selectsADrive() const {
  return _selectedDrive < DRIVES;
}

bool TridentController::isNotOnline() const {
  return !selectsADrive() || _drives[_selectedDrive]->isNotOnline();
}

bool TridentController::isNotReady() const {
  return !selectsADrive() || _drives[_selectedDrive]->isNotReady();
}

unsigned short TridentController::status() const {
  const bool headOverflow = selectsADrive() && _drives[_selectedDrive]->hasHeadOverflow();
  const bool deviceCheck  = selectsADrive() && _drives[_selectedDrive]->hasDeviceCheck();
  return Word16::fromInt(flag(headOverflow, HEAD_OVERFLOW) | flag(deviceCheck, DEVICE_CHECK) | flag(!selectsADrive(), NOT_SELECTED) |
                         flag(isNotOnline(), NOT_ON_LINE) | flag(isNotReady(), NOT_READY) | flag(_sectorOverflow, SECTOR_OVERFLOW) |
                         flag(_outputLate, OUTPUT_LATE) | flag(_inputLate, INPUT_LATE) | flag(_compareError, COMPARE_ERROR) | (_sector & SECTOR_COUNT));
}

int TridentController::flag(bool condition, unsigned short bit) const {
  return condition ? bit : 0;
}

void TridentController::loadTag(unsigned short word) {
  if (!_runEnable) {
    return;
  }
  _output.loadTag(word);
  startOutput();
  updateOutputWakeup();
}

void TridentController::loadData(unsigned short word) {
  if (!_runEnable) {
    return;
  }
  _output.loadData(word);
  startOutput();
  updateOutputWakeup();
}

void TridentController::startOutput() {
  if (!_outputHeld && !_writeStarted && _output.count() == 1 && !_scheduler->isWaiting(&_outputWordTime)) {
    _outputWordTime.connect(this);
    _scheduler->schedule(&_outputWordTime, AltoTiming::clockTime(DISK_WORD_NANOSECONDS));
  }
}

void TridentController::outputWordTime(long long skew) {
  if (_output.isEmpty() && !_writeStarted) {
    return;
  }
  if (_reading && _readCounted) {
    return;
  }
  if (_writeStarted && _output.isEmpty()) {
    _outputLate = true;
    endWrite();
    return;
  }
  const bool           wasTransferring = _reading || _writing;
  const bool           wasWriting      = _writing;
  const bool           isTag           = _output.isTag();
  const unsigned short word            = _output.take();
  if (!isTag) {
    takeData(word, skew);
  } else if (!_reading && !_writing) {
    executeTag(word);
  }
  if (_output.isEmpty()) {
    _waitingForEmpty = false;
  }
  if (!wasTransferring && _writing) {
    _scheduler->schedule(&_outputWordTime, wordsToCount(writeGapWords()) * AltoTiming::clockTime(DISK_WORD_NANOSECONDS) - skew);
  } else if (!wasTransferring && _reading) {
    _scheduler->schedule(&_outputWordTime, wordsToCount(startBitGapWords()) * AltoTiming::clockTime(DISK_WORD_NANOSECONDS) - skew);
  } else if (wasWriting && !_writing) {
    _scheduler->schedule(&_outputWordTime, wordsToCount(ECC_WORDS) * AltoTiming::clockTime(DISK_WORD_NANOSECONDS) - skew);
  } else if (_writeStarted || (!_output.isEmpty() && !_outputHeld)) {
    _scheduler->schedule(&_outputWordTime, AltoTiming::clockTime(DISK_WORD_NANOSECONDS) - skew);
  }
  updateOutputWakeup();
}

int TridentController::writeGapWords() const {
  return _record == 0 ? FIRST_WRITE_GAP_WORDS : NEXT_WRITE_GAP_WORDS;
}

int TridentController::startBitGapWords() const {
  const int readGapWords = _record == 0 ? FIRST_READ_GAP_WORDS : NEXT_READ_GAP_WORDS;
  return readGapWords > writeGapWords() ? readGapWords : writeGapWords();
}

int TridentController::wordsToCount(int gapWords) const {
  return gapWords + 1;
}

int TridentController::wordsToTheFirstDataWord() const {
  return 2;
}

void TridentController::takeData(unsigned short word, long long skew) {
  if (_reading) {
    _readWords   = wordsWithinTheRecord(word - 1);
    _readCounted = true;
    _readWordTime.connect(this);
    _scheduler->reschedule(&_readWordTime, wordsToTheFirstDataWord() * AltoTiming::clockTime(DISK_WORD_NANOSECONDS) - skew);
  } else if (_writing && !_writeCounted) {
    _writeWords   = wordsWithinTheRecord(word - 1);
    _writeCounted = true;
  } else if (_writing && !_writeStarted) {
    takeStartBit(word);
  } else if (_writeStarted) {
    writeWord(word);
  }
}

int TridentController::wordsWithinTheRecord(int words) const {
  const int recordWords = isInARecord() ? TridentDrive::wordsOf((DiskRecord) _record) : 0;
  return words < recordWords ? words : recordWords;
}

void TridentController::takeStartBit(unsigned short word) {
  _writeStarted = word == START_BIT;
  if (_writeStarted && _writeWords <= 0) {
    endWrite();
  }
}

void TridentController::startWrite() {
  _writing      = true;
  _writeCounted = false;
  _writeStarted = false;
  _writeIndex   = 0;
}

void TridentController::writeWord(unsigned short word) {
  if (isInARecord()) {
    _drives[_selectedDrive]->write(_sector, (DiskRecord) _record, _writeIndex, word);
  }
  _writeIndex++;
  _writeWords--;
  if (_writeWords <= 0) {
    endWrite();
  }
}

void TridentController::endWrite() {
  _writing      = false;
  _writeCounted = false;
  _writeStarted = false;
  _record++;
}

void TridentController::releaseOutput() {
  if (_outputHeld && !_output.isEmpty()) {
    _outputHeld = false;
    _outputWordTime.connect(this);
    _scheduler->reschedule(&_outputWordTime, AltoTiming::clockTime(DISK_WORD_NANOSECONDS));
  }
}

void TridentController::executeTag(unsigned short tag) {
  if ((tag & WAIT_FOR_SECTOR) != 0) {
    _outputHeld = true;
  }
  if ((tag & TAG_ENABLE) == 0) {
    return;
  }
  const unsigned short command = tag & TAG_COMMAND;
  if (command == SET_DRIVE) {
    selectDrive(tag & DRIVE_ADDRESS);
  }
  if (!selectsADrive()) {
    return;
  }
  if (command == SET_HEAD) {
    _drives[_selectedDrive]->setHead(tag & HEAD_ADDRESS);
  }
  if (command == SET_CYLINDER) {
    _drives[_selectedDrive]->setCylinder(tag & CYLINDER_ADDRESS);
  }
  if (command == CONTROL) {
    executeControl(tag);
  }
}

void TridentController::executeControl(unsigned short tag) {
  TridentDrive* const drive = _drives[_selectedDrive];
  if ((tag & HEAD_ADVANCE) != 0) {
    drive->advanceHead();
  }
  if ((tag & REZERO) != 0) {
    drive->rezero();
  }
  if ((tag & HEAD_SELECT) != 0) {
    drive->selectHead();
  }
  if ((tag & DEVICE_CHECK_RESET) != 0) {
    drive->resetDeviceCheck();
  }
  if ((tag & RESET_HEAD_REGISTER) != 0) {
    drive->resetHeadRegister();
  }
  if ((tag & READ) != 0 && drive->startTransfer()) {
    startRead();
  }
  if ((tag & WRITE) != 0 && drive->startTransfer()) {
    startWrite();
  }
}

void TridentController::startRead() {
  _reading       = true;
  _readCounted   = false;
  _readWords     = 0;
  _readIndex     = 0;
  _comparedWords = 0;
  _compareDone   = false;
}

void TridentController::readWordTime(long long skew) {
  if (!_reading) {
    return;
  }
  if (_readWords > 0) {
    readWord();
  } else {
    loadInput(0);
  }
  _readIndex++;
  _readWords--;
  if (_readWords > -ECC_WORDS) {
    _scheduler->schedule(&_readWordTime, AltoTiming::clockTime(DISK_WORD_NANOSECONDS) - skew);
  } else {
    endRead();
  }
}

void TridentController::readWord() {
  const unsigned short word = isInARecord() ? _drives[_selectedDrive]->read(_sector, (DiskRecord) _record, _readIndex) : GAP_WORD;
  loadInput(word);
  if (!_output.isEmpty() && !_output.isTag() && (!_compareDone || _comparedWords < ALWAYS_COMPARED_WORDS)) {
    compare(word);
  }
}

void TridentController::compare(unsigned short word) {
  const unsigned short expected = _output.take();
  if (expected == 0) {
    _compareDone = true;
  } else if (expected != word) {
    _compareError = true;
  }
  _comparedWords++;
  updateOutputWakeup();
}

void TridentController::endRead() {
  _reading = false;
  _record++;
  if (!_output.isEmpty() && !_outputHeld) {
    _scheduler->reschedule(&_outputWordTime, AltoTiming::clockTime(DISK_WORD_NANOSECONDS));
  }
}

void TridentController::loadInput(unsigned short word) {
  if (_input.isFull()) {
    _inputLate = true;
    return;
  }
  _input.load(word);
  updateInputWakeup();
}

int TridentController::inputCount() const {
  return _input.count();
}

unsigned short TridentController::takeInput() {
  if (_input.isEmpty()) {
    return 0;
  }
  const unsigned short word = _input.take();
  updateInputWakeup();
  return word;
}

void TridentController::updateInputWakeup() {
  if (_input.count() >= INPUT_WAKEUP_WORDS) {
    _wakeups->assertWakeup(Task::TRIDENT_INPUT);
  } else {
    _wakeups->removeWakeup(Task::TRIDENT_INPUT);
  }
}

void TridentController::waitForSector() {
  _waitingForSector = true;
  _wakeups->removeWakeup(Task::TRIDENT_OUTPUT);
}

void TridentController::waitForEmpty() {
  if (!_output.isEmpty()) {
    _waitingForEmpty = true;
    _wakeups->removeWakeup(Task::TRIDENT_OUTPUT);
  }
}

void TridentController::resetInputAndErrors() {
  _input.clear();
  _inputLate      = false;
  _compareError   = false;
  _outputLate     = false;
  _sectorOverflow = false;
  updateInputWakeup();
  if (selectsADrive()) {
    _drives[_selectedDrive]->resetErrors();
  }
}

void TridentController::updateOutputWakeup() {
  if (!_waitingForSector && !_waitingForEmpty && _output.count() <= OUTPUT_WAKEUP_WORDS) {
    _wakeups->assertWakeup(Task::TRIDENT_OUTPUT);
  } else {
    _wakeups->removeWakeup(Task::TRIDENT_OUTPUT);
  }
}

void TridentController::blockOutput() {
  _wakeups->removeWakeup(Task::TRIDENT_OUTPUT);
}

void TridentController::blockInput() {
  _wakeups->removeWakeup(Task::TRIDENT_INPUT);
}

void TridentController::addEventsTo(ScheduledEvents* events) {
  events->add("Trident sector pulse", &_sectorPulse);
  events->add("Trident output word time", &_outputWordTime);
  events->add("Trident read word time", &_readWordTime);
  for (int drive = 0; drive < DRIVES; drive++) {
    _drives[drive]->addEventsTo(events, drive);
  }
}

void TridentController::saveTo(SnapshotWriter* writer) const {
  for (int drive = 0; drive < DRIVES; drive++) {
    writer->openSection("drive " + Octal::text(drive));
    _drives[drive]->saveTo(writer);
    writer->closeSection();
  }
  writer->openSection("output FIFO");
  _output.saveTo(writer);
  writer->closeSection();
  writer->openSection("input FIFO");
  _input.saveTo(writer);
  writer->closeSection();
  writer->writeInt("selectedDrive", _selectedDrive);
  writer->writeInt("sector", _sector);
  writer->writeBool("runEnable", _runEnable);
  writer->writeBool("outputHeld", _outputHeld);
  writer->writeBool("waitingForSector", _waitingForSector);
  writer->writeBool("waitingForEmpty", _waitingForEmpty);
  writer->writeBool("reading", _reading);
  writer->writeBool("readCounted", _readCounted);
  writer->writeInt("readWords", _readWords);
  writer->writeInt("readIndex", _readIndex);
  writer->writeInt("record", _record);
  writer->writeInt("comparedWords", _comparedWords);
  writer->writeBool("compareDone", _compareDone);
  writer->writeBool("inputLate", _inputLate);
  writer->writeBool("compareError", _compareError);
  writer->writeBool("writing", _writing);
  writer->writeBool("writeCounted", _writeCounted);
  writer->writeBool("writeStarted", _writeStarted);
  writer->writeInt("writeWords", _writeWords);
  writer->writeInt("writeIndex", _writeIndex);
  writer->writeBool("outputLate", _outputLate);
  writer->writeBool("sectorOverflow", _sectorOverflow);
}

void TridentController::restoreFrom(SnapshotReader* reader) {
  for (int drive = 0; drive < DRIVES; drive++) {
    reader->openSection("drive " + Octal::text(drive));
    _drives[drive]->restoreFrom(reader);
    reader->closeSection();
  }
  reader->openSection("output FIFO");
  _output.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("input FIFO");
  _input.restoreFrom(reader);
  reader->closeSection();
  _selectedDrive    = reader->readInt("selectedDrive", _selectedDrive);
  _sector           = reader->readInt("sector", _sector);
  _runEnable        = reader->readBool("runEnable", _runEnable);
  _outputHeld       = reader->readBool("outputHeld", _outputHeld);
  _waitingForSector = reader->readBool("waitingForSector", _waitingForSector);
  _waitingForEmpty  = reader->readBool("waitingForEmpty", _waitingForEmpty);
  _reading          = reader->readBool("reading", _reading);
  _readCounted      = reader->readBool("readCounted", _readCounted);
  _readWords        = reader->readInt("readWords", _readWords);
  _readIndex        = reader->readInt("readIndex", _readIndex);
  _record           = reader->readInt("record", _record);
  _comparedWords    = reader->readInt("comparedWords", _comparedWords);
  _compareDone      = reader->readBool("compareDone", _compareDone);
  _inputLate        = reader->readBool("inputLate", _inputLate);
  _compareError     = reader->readBool("compareError", _compareError);
  _writing          = reader->readBool("writing", _writing);
  _writeCounted     = reader->readBool("writeCounted", _writeCounted);
  _writeStarted     = reader->readBool("writeStarted", _writeStarted);
  _writeWords       = reader->readInt("writeWords", _writeWords);
  _writeIndex       = reader->readInt("writeIndex", _writeIndex);
  _outputLate       = reader->readBool("outputLate", _outputLate);
  _sectorOverflow   = reader->readBool("sectorOverflow", _sectorOverflow);
  _sectorPulse.connect(this);
  _outputWordTime.connect(this);
  _readWordTime.connect(this);
}
