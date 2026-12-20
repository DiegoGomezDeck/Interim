#include "TridentController.hpp"

#include "microcode/Task.hpp"
#include "words/Word16.hpp"


TridentController::TridentController(Scheduler* scheduler, PriorityEncoder* wakeups) :
  _scheduler(scheduler),
  _wakeups(wakeups),
  _sectorPulse(),
  _output(),
  _outputWordTime(),
  _selectedDrive(0),
  _sector(0),
  _runEnable(false),
  _outputHeld(false),
  _waitingForSector(false),
  _waitingForEmpty(false)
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

void TridentController::loadPack(int drive, TridentPack* pack) {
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
  _runEnable = false;
  _wakeups->removeWakeup(Task::TRIDENT_OUTPUT);
  _wakeups->removeWakeup(Task::TRIDENT_INPUT);
}

void TridentController::sectorPulse(long long skew) {
  _scheduler->schedule(&_sectorPulse, SECTOR_NANOSECONDS - skew);
  if (isNotOnline()) {
    return;
  }
  _sector = (_sector + 1) % SECTORS;
  if (_runEnable && !isNotReady()) {
    _waitingForSector = false;
    _wakeups->assertWakeup(Task::TRIDENT_OUTPUT);
  }
  releaseOutput();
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
                         flag(isNotOnline(), NOT_ON_LINE) | flag(isNotReady(), NOT_READY) | (_sector & SECTOR_COUNT));
}

int TridentController::flag(bool condition, unsigned short bit) const {
  return condition ? bit : 0;
}

void TridentController::loadTag(unsigned short word) {
  _output.loadTag(word);
  startOutput();
  updateOutputWakeup();
}

void TridentController::loadData(unsigned short word) {
  _output.loadData(word);
  startOutput();
  updateOutputWakeup();
}

void TridentController::startOutput() {
  if (!_outputHeld && _output.count() == 1) {
    _outputWordTime.connect(this);
    _scheduler->schedule(&_outputWordTime, COMMAND_WORD_NANOSECONDS);
  }
}

void TridentController::outputWordTime() {
  const bool           isTag = _output.isTag();
  const unsigned short word  = _output.take();
  if (isTag) {
    executeTag(word);
  }
  if (_output.isEmpty()) {
    _waitingForEmpty = false;
  } else if (!_outputHeld) {
    _scheduler->schedule(&_outputWordTime, COMMAND_WORD_NANOSECONDS);
  }
  updateOutputWakeup();
}

void TridentController::releaseOutput() {
  if (_outputHeld && !_output.isEmpty()) {
    _outputHeld = false;
    _outputWordTime.connect(this);
    _scheduler->schedule(&_outputWordTime, COMMAND_WORD_NANOSECONDS);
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
