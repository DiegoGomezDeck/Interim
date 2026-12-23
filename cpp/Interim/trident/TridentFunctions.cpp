#include "TridentFunctions.hpp"

#include "cpu/AddressModifier.hpp"
#include "cpu/BusSource.hpp"
#include "cpu/RAMRelatedFunctions.hpp"
#include "words/Word16.hpp"

#include <stdexcept>


TridentFunctions::TridentFunctions(TridentController* controller) :
  _controller(controller)
{
}

bool TridentFunctions::isEmulated(const MicroInstruction& instruction) const {
  return (!instruction.hasTaskSpecificF1() || isEmulated(instruction.f1())) && (!instruction.hasTaskSpecificF2() || isEmulated(instruction.f2()));
}

void TridentFunctions::answer(const MicroInstruction& instruction, const Registers& registers, TaskAnswers* answers) {
  if (!isEmulated(instruction)) {
    answers->refuse();
    return;
  }
  answers->andOntoTheBUS(busAND(instruction));
}

bool TridentFunctions::isEmulated(SpecialFunction1 f1) const {
  return RAMRelatedFunctions::isRAMRelated(f1);
}

bool TridentFunctions::isEmulated(SpecialFunction2 f2) const {
  return f2 != SpecialFunction2::TASK_SPECIFIC_11;
}

unsigned short TridentFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  throw std::logic_error("the RAM board's S registers are the Trident tasks' task-specific bus sources, as they are RAM-related tasks");
}

unsigned short TridentFunctions::busAND(const MicroInstruction& instruction) {
  if (instruction.f2() == STATUS) {
    return _controller->status();
  }
  if (instruction.f2() == SpecialFunction2::LOAD_MD && instruction.bs() == BusSource::NONE) {
    return _controller->takeInput();
  }
  return Word16::ALL_ONES;
}

int TridentFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  throw std::logic_error("the Trident tasks define no task-specific F1");
}

int TridentFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  const SpecialFunction2 f2 = instruction.f2();
  if (f2 == KTAG) {
    _controller->loadTag(bus);
  }
  if (f2 == KDTA) {
    _controller->loadData(bus);
  }
  if (f2 == WAIT || f2 == WAIT_15) {
    _controller->waitForSector();
  }
  if (f2 == RESET) {
    _controller->resetInputAndErrors();
  }
  if (f2 == EMPTY) {
    _controller->waitForEmpty();
  }
  return AddressModifier::NONE;
}

void TridentFunctions::switchedTo() {
}

void TridentFunctions::executing() {
}
