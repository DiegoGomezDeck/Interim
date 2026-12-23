#ifndef PARTFunctions_hpp
#define PARTFunctions_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/TaskAnswers.hpp"
#include "cpu/TaskSpecificFunctions.hpp"


class PARTFunctions : public TaskSpecificFunctions {
private:
  PriorityEncoder* const _wakeups;

public:
  explicit PARTFunctions(PriorityEncoder* wakeups);

  bool isEmulated(const MicroInstruction& instruction) const;

  void answer(const MicroInstruction& instruction, const Registers& registers, TaskAnswers* answers);

  unsigned short executeBS(const MicroInstruction& instruction, Registers* loadableRegisters);

  int executeF1(SpecialFunction1 f1, unsigned short bus);

  int executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters);

  void block();

  void switchedTo();

  void executing();

};


#endif
