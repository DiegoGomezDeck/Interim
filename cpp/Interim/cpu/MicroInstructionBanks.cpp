#include "MicroInstructionBanks.hpp"


MicroInstructionBanks::MicroInstructionBanks(const MicroInstructionMemory* rom0, const ControlRAM* ram, const ControlMemoryConfiguration* configuration) :
  _rom0(rom0),
  _ram(ram),
  _configuration(configuration),
  _resetModeRegister(ALL_ONES)
{
  reset();
}

const MicroInstructionMemory* MicroInstructionBanks::rom0() const {
  return _rom0;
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
  if (bank(task) == MicroInstructionBank::ROM0) {
    return _rom0->read(address);
  }
  return _ram->read(bank(task), address);
}

void MicroInstructionBanks::switchMode(Task task, int next) {
  _banks[(int) task] = _configuration->switchMode(bank(task), next);
}

void MicroInstructionBanks::reset() {
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    _banks[task] = (_resetModeRegister & (1 << task)) != 0 ? MicroInstructionBank::ROM0 : MicroInstructionBank::RAM0;
  }
  _resetModeRegister = ALL_ONES;
}

void MicroInstructionBanks::saveTo(SnapshotWriter* writer) const {
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    writer->writeInt((int) _banks[task]);
  }
  writer->writeWord(_resetModeRegister);
}

void MicroInstructionBanks::restoreFrom(SnapshotReader* reader) {
  for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
    _banks[task] = (MicroInstructionBank) reader->readInt();
  }
  _resetModeRegister = reader->readWord();
}
