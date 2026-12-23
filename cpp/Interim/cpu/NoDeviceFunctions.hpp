#ifndef NoDeviceFunctions_hpp
#define NoDeviceFunctions_hpp

#include "cpu/TaskAnswers.hpp"
#include "cpu/TaskSpecificFunctions.hpp"


class NoDeviceFunctions : public TaskSpecificFunctions {
public:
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
