#ifndef MicroInstructionBanks_hpp
#define MicroInstructionBanks_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "cpu/Task.hpp"


class MicroInstructionBanks {
private:
  const MicroInstructionMemory* const _rom0;
  const MicroInstructionMemory* const _ram0;
  MicroInstructionBank                _banks[PriorityEncoder::TASK_COUNT];

public:
  MicroInstructionBanks(const MicroInstructionMemory* rom0, const MicroInstructionMemory* ram0);

  MicroInstructionBank bank(Task task) const;

  const MicroInstruction& read(Task task, int address) const;

  void switchMode(Task task);

};


#endif
