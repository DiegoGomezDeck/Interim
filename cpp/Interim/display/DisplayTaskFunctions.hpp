#ifndef DisplayTaskFunctions_hpp
#define DisplayTaskFunctions_hpp

#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "cpu/TaskSpecificFunctions.hpp"
#include "display/DisplayController.hpp"
#include "microcode/Task.hpp"


class DisplayTaskFunctions : public TaskSpecificFunctions {
private:
  static const unsigned short ALL_ONES = 0177777;

  const Task _task;

protected:
  static const int NO_MODIFIER = 0;
  static const int ONE         = 1;

  DisplayController* const _controller;

  virtual bool definesF2(SpecialFunction2 f2) const = 0;

  virtual int executeDefinedF2(const MicroInstruction& instruction, unsigned short bus) = 0;

  void removeWakeup();

  int condition(bool flag) const;

public:
  DisplayTaskFunctions(DisplayController* controller, Task task);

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
