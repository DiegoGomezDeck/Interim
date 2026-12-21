#ifndef PARTFunctions_hpp
#define PARTFunctions_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/TaskSpecificFunctions.hpp"


class PARTFunctions : public TaskSpecificFunctions {
private:
  static const int NO_MODIFIER = 0;

  PriorityEncoder* const _wakeups;

public:
  explicit PARTFunctions(PriorityEncoder* wakeups);

  bool isEmulated(const MicroInstruction& instruction) const;

  int rsel(const MicroInstruction& instruction, const Registers& registers) const;

  unsigned short executeBS(const MicroInstruction& instruction, Registers* loadableRegisters);

  unsigned short busAND(const MicroInstruction& instruction);

  void executeF1(SpecialFunction1 f1, unsigned short bus);

  int executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters);

  bool replacesLoadR(const MicroInstruction& instruction) const;

  void block();

  void switchedTo();

  void executing();

};


#endif
