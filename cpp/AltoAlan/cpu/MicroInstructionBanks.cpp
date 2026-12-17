#include "MicroInstructionBanks.hpp"


MicroInstructionBanks::MicroInstructionBanks(const MicroInstructionMemory* rom0, const MicroInstructionMemory* ram0) :
  _rom0(rom0),
  _ram0(ram0),
  _resetModeRegister(ALL_ONES)
{
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    _banks[task] = MicroInstructionBank::ROM0;
  }
}

MicroInstructionBank MicroInstructionBanks::bank(Task task) const {
  return _banks[(int) task];
}

unsigned short MicroInstructionBanks::resetModeRegister() const {
  return _resetModeRegister;
}

void MicroInstructionBanks::loadResetModeRegister(unsigned short bus) {
  _resetModeRegister = bus;
}

const MicroInstruction& MicroInstructionBanks::read(Task task, int address) const {
  if (bank(task) == MicroInstructionBank::RAM0) {
    return _ram0->read(address);
  }
  return _rom0->read(address);
}

void MicroInstructionBanks::switchMode(Task task) {
  _banks[(int) task] = bank(task) == MicroInstructionBank::ROM0 ? MicroInstructionBank::RAM0 : MicroInstructionBank::ROM0;
}

void MicroInstructionBanks::reset() {
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    _banks[task] = (_resetModeRegister & (1 << task)) != 0 ? MicroInstructionBank::ROM0 : MicroInstructionBank::RAM0;
  }
  _resetModeRegister = ALL_ONES;
}
