#include "OrbitFunctions.hpp"

#include <stdexcept>


OrbitFunctions::OrbitFunctions(OrbitController* orbit) :
  _orbit(orbit)
{
}

bool OrbitFunctions::isEmulated(const MicroInstruction& instruction) const {
  const SpecialFunction1 f1         = instruction.f1();
  const bool             f1Emulated = !instruction.hasTaskSpecificF1() || f1 == ORBITDWC || f1 == ORBITDBCWID || f1 == ORBITDATA || f1 == ORBITSTATUS;
  const bool             f2Emulated = !instruction.hasTaskSpecificF2() || instruction.f2() != UNDECODED_F2;
  return !instruction.hasTaskSpecificBS() && f1Emulated && f2Emulated;
}

int OrbitFunctions::rsel(const MicroInstruction& instruction, const Registers& registers) const {
  return instruction.rsel();
}

unsigned short OrbitFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  throw std::logic_error("the Orbit task's task-specific bus sources are not emulated yet");
}

unsigned short OrbitFunctions::busAND(const MicroInstruction& instruction) {
  const SpecialFunction1 f1 = instruction.f1();
  if (f1 == ORBITDWC) {
    return _orbit->deltaWC();
  }
  if (f1 == ORBITDBCWID) {
    return _orbit->dbcWidthRead();
  }
  if (f1 == ORBITDATA) {
    return _orbit->outputData();
  }
  if (f1 == ORBITSTATUS) {
    return _orbit->status();
  }
  return ALL_ONES;
}

int OrbitFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  if (f1 == ORBITSTATUS && !_orbit->iacs()) {
    return NEXT_7;
  }
  return NONE;
}

int OrbitFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  return NONE;
}

bool OrbitFunctions::replacesLoadR(const MicroInstruction& instruction) const {
  return false;
}

void OrbitFunctions::block() {
}

void OrbitFunctions::switchedTo() {
}

void OrbitFunctions::executing() {
}
