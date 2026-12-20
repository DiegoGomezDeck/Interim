#include "RAMRelatedFunctions.hpp"

#include "words/Word16.hpp"


RAMRelatedFunctions::RAMRelatedFunctions(ControlRAM* controlRAM, MicroInstructionBanks* microInstructionBanks) :
  _controlRAM(controlRAM),
  _microInstructionBanks(microInstructionBanks),
  _switchesMode(false),
  _writesRAM(false),
  _readsRAM(false),
  _stopsSystemClock(false),
  _spentSystemClockStop(false)
{
}

bool RAMRelatedFunctions::isRAMRelated(SpecialFunction1 f1) {
  return f1 == SWMODE || f1 == WRTRAM || f1 == RDRAM || f1 == RMR;
}

void RAMRelatedFunctions::executeF1(SpecialFunction1 f1, unsigned short aluOutput) {
  _switchesMode = f1 == SWMODE;
  _writesRAM    = f1 == WRTRAM;
  _readsRAM     = f1 == RDRAM;
  if (f1 == RMR) {
    _microInstructionBanks->loadResetModeRegister(aluOutput);
  }
}

bool RAMRelatedFunctions::stopsSystemClock() const {
  return _stopsSystemClock;
}

bool RAMRelatedFunctions::takesSystemClockStop() {
  const bool stops  = _stopsSystemClock;
  _stopsSystemClock = false;
  return stops;
}

bool RAMRelatedFunctions::spendsSystemClockStopInMemoryWait() {
  if (!(_readsRAM || _writesRAM) || _spentSystemClockStop) {
    return false;
  }
  _spentSystemClockStop = true;
  return true;
}

void RAMRelatedFunctions::stopSystemClock() {
  _stopsSystemClock     = !_spentSystemClockStop;
  _spentSystemClockStop = false;
}

bool RAMRelatedFunctions::accessesUndefinedBank() const {
  return (_readsRAM || _writesRAM) && _controlRAM->selectsUndefinedBank();
}

void RAMRelatedFunctions::completeSWMODE(Task task, int next) {
  if (_switchesMode) {
    _microInstructionBanks->switchMode(task, next);
    _switchesMode = false;
  }
}

unsigned short RAMRelatedFunctions::completeRDRAM(unsigned short bus, int mpc) {
  if (!_readsRAM) {
    return bus;
  }
  _readsRAM = false;
  stopSystemClock();
  return Word16::fromInt(bus & _controlRAM->readHalfword(_microInstructionBanks->rom0(), mpc));
}

void RAMRelatedFunctions::completeWRTRAM(unsigned short m, unsigned short aluOutput) {
  if (_writesRAM) {
    _controlRAM->write(m, aluOutput);
    _writesRAM = false;
    stopSystemClock();
  }
}

void RAMRelatedFunctions::saveTo(SnapshotWriter* writer) const {
  writer->writeBool(_switchesMode);
  writer->writeBool(_writesRAM);
  writer->writeBool(_readsRAM);
  writer->writeBool(_stopsSystemClock);
  writer->writeBool(_spentSystemClockStop);
}

void RAMRelatedFunctions::restoreFrom(SnapshotReader* reader) {
  _switchesMode         = reader->readBool();
  _writesRAM            = reader->readBool();
  _readsRAM             = reader->readBool();
  _stopsSystemClock     = reader->readBool();
  _spentSystemClockStop = reader->readBool();
}
