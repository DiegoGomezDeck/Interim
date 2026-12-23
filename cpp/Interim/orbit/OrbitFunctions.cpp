#include "OrbitFunctions.hpp"

#include "cpu/AddressModifier.hpp"
#include "words/Word16.hpp"

#include <stdexcept>


OrbitFunctions::OrbitFunctions(OrbitController* orbit) :
  _orbit(orbit)
{
}

bool OrbitFunctions::isEmulated(const MicroInstruction& instruction) const {
  return !instruction.hasTaskSpecificF2() || instruction.f2() != UNDECODED_F2;
}

void OrbitFunctions::answer(const MicroInstruction& instruction, const Registers& registers, TaskAnswers* answers) {
  if (!isEmulated(instruction)) {
    answers->refuse();
    return;
  }
  answers->andOntoTheBUS(busAND(instruction));
}

unsigned short OrbitFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  throw std::logic_error("the RAM board's S registers are the Orbit task's task-specific bus sources, as it is a RAM-related task");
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
  return Word16::ALL_ONES;
}

int OrbitFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  if (f1 == ORBITSTATUS && !_orbit->iacs()) {
    return AddressModifier::NEXT_7;
  }
  return AddressModifier::NONE;
}

int OrbitFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  const SpecialFunction2 f2 = instruction.f2();
  if (f2 == ORBITDBCWIDSET) {
    _orbit->dbcWidthSet(bus);
  } else if (f2 == ORBITXY) {
    _orbit->xy(bus);
  } else if (f2 == ORBITHEIGHT) {
    _orbit->height(bus);
    return _orbit->refresh() ? AddressModifier::NEXT_7 : AddressModifier::NONE;
  } else if (f2 == ORBITFONT) {
    _orbit->fontData(bus);
  } else if (f2 == ORBITINK) {
    _orbit->ink(bus);
  } else if (f2 == ORBITCONTROL) {
    _orbit->control(bus);
  } else if (f2 == ORBITROSCMD) {
    _orbit->rosCommand(bus);
  }
  return AddressModifier::NONE;
}

void OrbitFunctions::block() {
  _orbit->block();
}

void OrbitFunctions::switchedTo() {
}

void OrbitFunctions::executing() {
}
