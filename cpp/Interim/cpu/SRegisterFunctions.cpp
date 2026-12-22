#include "SRegisterFunctions.hpp"

#include "cpu/Bus.hpp"
#include "words/Word16.hpp"


SRegisterFunctions::SRegisterFunctions(const ControlMemoryConfiguration* configuration) :
  _configuration(configuration)
{
  reset();
}

unsigned short SRegisterFunctions::executeBS(Task task, const MicroInstruction& instruction, Registers* loadableRegisters) const {
  const int bank = _banks[(int) task];
  if (instruction.bs() == LOAD_SLOCATION) {
    loadableRegisters->loadS(bank, instruction.rsel(), loadableRegisters->m());
    return Bus::UNDRIVEN;
  }
  if (instruction.rsel() == LREG) {
    return loadableRegisters->m();
  }
  return loadableRegisters->s(bank, instruction.rsel());
}

void SRegisterFunctions::selectBank(Task task, unsigned short bus) {
  _banks[(int) task] = _configuration->sRegisterBank(bus);
}

void SRegisterFunctions::reset() {
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    _banks[task] = 0;
  }
}

void SRegisterFunctions::saveTo(SnapshotWriter* writer) const {
  writer->openBlock("banks");
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    writer->appendWord(Word16::fromInt(_banks[task]));
  }
  writer->closeBlock();
}

void SRegisterFunctions::restoreFrom(SnapshotReader* reader) {
  reader->openBlock("banks", PriorityEncoder::TASK_COUNT);
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    _banks[task] = reader->nextWord(Word16::fromInt(_banks[task]));
  }
  reader->closeBlock();
}
