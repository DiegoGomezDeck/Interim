#include "doctest.h"

#include "activity/CountingTaskSpecificFunctions.hpp"
#include "activity/TaskActivity.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/TaskSpecificFunctions.hpp"
#include "microcode/Task.hpp"


static const int            RSEL         = 013;
static const unsigned short BUS_SOURCE   = 0123456;
static const unsigned short F1_MASK      = 0177400;
static const int            F1_NEXT_BITS = 4;
static const int            NEXT_BITS    = 2;
static const unsigned short BUS          = 0054321;
static const unsigned int   INSTRUCTION  = 0;

class TaskSpecificFunctionsRecorder : public TaskSpecificFunctions {
private:
  mutable const MicroInstruction* _instruction;
  mutable const Registers*        _readRegisters;
  Registers*                      _loadableRegisters;
  SpecialFunction1                _f1;
  unsigned short                  _bus;
  int                             _blocks;
  int                             _switches;
  int                             _executions;

public:
  TaskSpecificFunctionsRecorder() :
  _instruction(NULL),
  _readRegisters(NULL),
  _loadableRegisters(NULL),
  _f1(SpecialFunction1::NONE),
  _bus(0),
  _blocks(0),
  _switches(0),
  _executions(0)
  {
  }

  const MicroInstruction* instruction() const {
    return _instruction;
  }

  const Registers* readRegisters() const {
    return _readRegisters;
  }

  Registers* loadableRegisters() const {
    return _loadableRegisters;
  }

  SpecialFunction1 f1() const {
    return _f1;
  }

  unsigned short bus() const {
    return _bus;
  }

  int blocks() const {
    return _blocks;
  }

  int switches() const {
    return _switches;
  }

  int executions() const {
    return _executions;
  }

  bool isEmulated(const MicroInstruction& instruction) const override {
    _instruction = &instruction;
    return false;
  }

  int rsel(const MicroInstruction& instruction, const Registers& registers) const override {
    _instruction   = &instruction;
    _readRegisters = &registers;
    return RSEL;
  }

  unsigned short executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) override {
    _instruction       = &instruction;
    _loadableRegisters = loadableRegisters;
    return BUS_SOURCE;
  }

  unsigned short busAND(const MicroInstruction& instruction) override {
    _instruction = &instruction;
    return F1_MASK;
  }

  int executeF1(SpecialFunction1 f1, unsigned short bus) override {
    _f1  = f1;
    _bus = bus;
    return F1_NEXT_BITS;
  }

  int executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) override {
    _instruction       = &instruction;
    _bus               = bus;
    _loadableRegisters = loadableRegisters;
    return NEXT_BITS;
  }

  bool replacesLoadR(const MicroInstruction& instruction) const override {
    _instruction = &instruction;
    return true;
  }

  void block() override {
    _blocks++;
  }

  void switchedTo() override {
    _switches++;
  }

  void executing() override {
    _executions++;
  }
};

TEST_CASE("CountingTaskSpecificFunctions passes each decoding question to the functions it decorates, with the same microinstruction and registers, and answers what they answer") {
  const MicroInstruction        instruction(INSTRUCTION);
  const Registers               registers;
  TaskSpecificFunctionsRecorder functions;
  TaskActivity                  activity;
  CountingTaskSpecificFunctions counting(&functions, Task::KWD, &activity);
  CHECK(counting.isEmulated(instruction) == false);
  CHECK(functions.instruction() == &instruction);
  CHECK(counting.rsel(instruction, registers) == RSEL);
  CHECK(functions.readRegisters() == &registers);
  CHECK(counting.busAND(instruction) == F1_MASK);
  CHECK(counting.replacesLoadR(instruction) == true);
  CHECK(activity.countedCycles() == 0);
}

TEST_CASE("CountingTaskSpecificFunctions passes the BS, F1 and F2 to the functions it decorates, with the same arguments, and answers what they answer") {
  const MicroInstruction        instruction(INSTRUCTION);
  Registers                     registers;
  TaskSpecificFunctionsRecorder functions;
  TaskActivity                  activity;
  CountingTaskSpecificFunctions counting(&functions, Task::KWD, &activity);
  CHECK(counting.executeBS(instruction, &registers) == BUS_SOURCE);
  CHECK(functions.loadableRegisters() == &registers);
  CHECK(counting.executeF1(SpecialFunction1::TASK_SPECIFIC_14, BUS) == F1_NEXT_BITS);
  CHECK(functions.f1() == SpecialFunction1::TASK_SPECIFIC_14);
  CHECK(functions.bus() == BUS);
  CHECK(counting.executeF2(instruction, BUS, &registers) == NEXT_BITS);
  CHECK(functions.instruction() == &instruction);
  CHECK(activity.countedCycles() == 0);
}

TEST_CASE("CountingTaskSpecificFunctions passes BLOCK and the task switches to the functions it decorates") {
  TaskSpecificFunctionsRecorder functions;
  TaskActivity                  activity;
  CountingTaskSpecificFunctions counting(&functions, Task::KWD, &activity);
  counting.block();
  counting.switchedTo();
  counting.switchedTo();
  CHECK(functions.blocks() == 1);
  CHECK(functions.switches() == 2);
  CHECK(activity.countedCycles() == 0);
}

TEST_CASE("CountingTaskSpecificFunctions passes each executing cycle to the functions it decorates and counts it as a cycle of its task, as Processor calls executing() once a cycle for the executing task") {
  TaskSpecificFunctionsRecorder functions;
  TaskActivity                  activity;
  CountingTaskSpecificFunctions counting(&functions, Task::KWD, &activity);
  counting.executing();
  counting.executing();
  CHECK(functions.executions() == 2);
  CHECK(activity.cycles(Task::KWD) == 2);
  CHECK(activity.countedCycles() == 2);
}
