#ifndef CountingTaskSpecificFunctions_hpp
#define CountingTaskSpecificFunctions_hpp

#include "activity/TaskActivity.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/TaskSpecificFunctions.hpp"
#include "microcode/Task.hpp"


class CountingTaskSpecificFunctions : public TaskSpecificFunctions {
private:
  TaskSpecificFunctions* const _functions;
  const Task                   _task;
  TaskActivity* const          _activity;

public:
  CountingTaskSpecificFunctions(TaskSpecificFunctions* functions, Task task, TaskActivity* activity);

  bool isEmulated(const MicroInstruction& instruction) const;

  int rsel(const MicroInstruction& instruction, const Registers& registers) const;

  unsigned short executeBS(const MicroInstruction& instruction, Registers* loadableRegisters);

  unsigned short f1BusSource(const MicroInstruction& instruction) const;

  void executeF1(SpecialFunction1 f1, unsigned short bus);

  int executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters);

  bool replacesLoadR(const MicroInstruction& instruction) const;

  void block();

  void switchedTo();

  void executing();

};


#endif
