#include "MicroInstructionBanks.hpp"


MicroInstructionBanks::MicroInstructionBanks(const MicroInstructionMemory* rom0, const MicroInstructionMemory* ram0) :
  _rom0(rom0),
  _ram0(ram0)
{
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    _banks[task] = MicroInstructionBank::ROM0;
  }
}

MicroInstructionBank MicroInstructionBanks::bank(Task task) const {
  return _banks[(int) task];
}

const MicroInstruction& MicroInstructionBanks::read(Task task, int address) const {
  return _rom0->read(address);
}
