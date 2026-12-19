#ifndef MicroInstructionBanks_hpp
#define MicroInstructionBanks_hpp

#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "cpu/Task.hpp"


class MicroInstructionBanks {
private:
  static const unsigned short         ALL_ONES       = 0177777;
  static const int                    RAM_BANK_WORDS = 1024;

  const MicroInstructionMemory* const _rom0;
  const MicroInstructionMemory* const _ram;
  const ControlMemoryConfiguration*   _configuration;
  MicroInstructionBank                _banks[PriorityEncoder::TASK_COUNT];
  unsigned short                      _resetModeRegister;

public:
  MicroInstructionBanks(const MicroInstructionMemory* rom0, const MicroInstructionMemory* ram, const ControlMemoryConfiguration* configuration);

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
