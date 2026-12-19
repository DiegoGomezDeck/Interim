#include "CountingTaskSpecificFunctions.hpp"


CountingTaskSpecificFunctions::CountingTaskSpecificFunctions(TaskSpecificFunctions* functions, Task task, TaskActivity* activity) :
  _functions(functions),
  _task(task),
  _activity(activity)
{
}

bool CountingTaskSpecificFunctions::isEmulated(const MicroInstruction& instruction) const {
  return _functions->isEmulated(instruction);
}

int CountingTaskSpecificFunctions::rsel(const MicroInstruction& instruction, const Registers& registers) const {
  return _functions->rsel(instruction, registers);
}

unsigned short CountingTaskSpecificFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  return _functions->executeBS(instruction, loadableRegisters);
}

unsigned short CountingTaskSpecificFunctions::f1BusSource(const MicroInstruction& instruction) const {
  return _functions->f1BusSource(instruction);
}

void CountingTaskSpecificFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  _functions->executeF1(f1, bus);
}

int CountingTaskSpecificFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  return _functions->executeF2(instruction, bus, loadableRegisters);
}

bool CountingTaskSpecificFunctions::replacesLoadR(const MicroInstruction& instruction) const {
  return _functions->replacesLoadR(instruction);
}

void CountingTaskSpecificFunctions::block() {
  _functions->block();
}

void CountingTaskSpecificFunctions::switchedTo() {
  _functions->switchedTo();
}

void CountingTaskSpecificFunctions::executing() {
  _functions->executing();
  _activity->countCycle(_task);
}
