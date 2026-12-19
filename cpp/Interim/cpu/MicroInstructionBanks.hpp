#ifndef MicroInstructionBanks_hpp
#define MicroInstructionBanks_hpp

#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/ControlRAM.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "microcode/Task.hpp"


class MicroInstructionBanks {
private:
  static const unsigned short         ALL_ONES = 0177777;

  const MicroInstructionMemory* const _rom0;
  const ControlRAM* const             _ram;
  const ControlMemoryConfiguration*   _configuration;
  MicroInstructionBank                _banks[PriorityEncoder::TASK_COUNT];
  unsigned short                      _resetModeRegister;

public:
  MicroInstructionBanks(const MicroInstructionMemory* rom0, const ControlRAM* ram, const ControlMemoryConfiguration* configuration);

  void configure(const ControlMemoryConfiguration* configuration);

  const MicroInstructionMemory* rom0() const;

  MicroInstructionBank bank(Task task) const;

  unsigned short resetModeRegister() const;

  void loadResetModeRegister(unsigned short bus);

  const MicroInstruction& read(Task task, int address) const;

  void switchMode(Task task, int next);

  void reset();

};


#endif
