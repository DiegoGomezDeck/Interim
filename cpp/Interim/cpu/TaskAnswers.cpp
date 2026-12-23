#include "TaskAnswers.hpp"

#include "cpu/Bus.hpp"


TaskAnswers::TaskAnswers() :
  _emulated(true),
  _replacesLoadR(false),
  _busAND(Bus::UNDRIVEN),
  _rsel(0)
{
}

void TaskAnswers::startFor(const MicroInstruction& instruction) {
  _emulated      = true;
  _replacesLoadR = false;
  _busAND        = Bus::UNDRIVEN;
  _rsel          = instruction.rsel();
}

void TaskAnswers::refuse() {
  _emulated = false;
}

void TaskAnswers::replaceLoadR() {
  _replacesLoadR = true;
}

void TaskAnswers::andOntoTheBUS(unsigned short word) {
  _busAND = word;
}

void TaskAnswers::selectR(int rsel) {
  _rsel = rsel;
}

bool TaskAnswers::isEmulated() const {
  return _emulated;
}

bool TaskAnswers::replacesLoadR() const {
  return _replacesLoadR;
}

unsigned short TaskAnswers::busAND() const {
  return _busAND;
}

int TaskAnswers::rsel() const {
  return _rsel;
}
