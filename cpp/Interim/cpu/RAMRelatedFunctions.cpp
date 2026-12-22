#include "RAMRelatedFunctions.hpp"

#include "words/Word16.hpp"


RAMRelatedFunctions::RAMRelatedFunctions(ControlRAM* controlRAM, MicroInstructionBanks* microInstructionBanks) :
  _controlRAM(controlRAM),
  _microInstructionBanks(microInstructionBanks),
  _switchesMode(false),
  _writesRAM(false),
  _readsRAM(false),
  _systemClockStop(SystemClockStop::NONE)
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

bool RAMRelatedFunctions::stopsNextCycle() const {
  return _systemClockStop == SystemClockStop::PENDING;
}

void RAMRelatedFunctions::consumeNextCycleStop() {
  _systemClockStop = SystemClockStop::NONE;
}

bool RAMRelatedFunctions::spendsSystemClockStopInMemoryWait() {
  if (!(_readsRAM || _writesRAM) || _systemClockStop == SystemClockStop::SPENT_IN_MEMORY_WAIT) {
    return false;
  }
  _systemClockStop = SystemClockStop::SPENT_IN_MEMORY_WAIT;
  return true;
}

void RAMRelatedFunctions::stopSystemClock() {
  _systemClockStop = _systemClockStop == SystemClockStop::SPENT_IN_MEMORY_WAIT ? SystemClockStop::NONE : SystemClockStop::PENDING;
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
  writer->writeBool("switchesMode", _switchesMode);
  writer->writeBool("writesRAM", _writesRAM);
  writer->writeBool("readsRAM", _readsRAM);
  writer->writeInt("systemClockStop", (int) _systemClockStop);
}

void RAMRelatedFunctions::restoreFrom(SnapshotReader* reader) {
  _switchesMode    = reader->readBool("switchesMode", _switchesMode);
  _writesRAM       = reader->readBool("writesRAM", _writesRAM);
  _readsRAM        = reader->readBool("readsRAM", _readsRAM);
  _systemClockStop = (SystemClockStop) reader->readInt("systemClockStop", (int) _systemClockStop);
}
