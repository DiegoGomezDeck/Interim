#include "TridentController.hpp"

#include "microcode/Task.hpp"
#include "words/Word16.hpp"


TridentController::TridentController(Scheduler* scheduler, PriorityEncoder* wakeups) :
  _scheduler(scheduler),
  _wakeups(wakeups),
  _sectorPulse(),
  _selectedDrive(0),
  _sector(0),
  _runEnable(false)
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
    _runEnable = true;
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
    _wakeups->assertWakeup(Task::TRIDENT_OUTPUT);
  }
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

void TridentController::blockOutput() {
  _wakeups->removeWakeup(Task::TRIDENT_OUTPUT);
}

void TridentController::blockInput() {
  _wakeups->removeWakeup(Task::TRIDENT_INPUT);
}
