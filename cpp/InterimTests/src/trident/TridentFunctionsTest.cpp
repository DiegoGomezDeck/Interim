#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "cpu/RAMRelatedFunctions.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "microcode/Task.hpp"
#include "timing/Scheduler.hpp"
#include "trident/TridentController.hpp"
#include "trident/TridentInputFunctions.hpp"
#include "trident/TridentOutputFunctions.hpp"


static const int            BS_OFFSET      = 20;
static const int            F1_OFFSET      = 16;
static const int            F2_OFFSET      = 12;
static const unsigned short RUN_ENABLE_ON  = 040;
static const unsigned short ALL_ONES       = 0177777;
static const unsigned short NOT_ON_LINE    = 0004000;
static const unsigned short NOT_READY      = 0002000;

static MicroInstruction microInstruction(BusSource bs, SpecialFunction1 f1, SpecialFunction2 f2) {
  return MicroInstruction((unsigned int) bs << BS_OFFSET | (unsigned int) f1 << F1_OFFSET | (unsigned int) f2 << F2_OFFSET);
}

static MicroInstruction withF2(SpecialFunction2 f2) {
  return microInstruction(BusSource::READ_R, SpecialFunction1::NONE, f2);
}

static MicroInstruction withF1(SpecialFunction1 f1) {
  return microInstruction(BusSource::READ_R, f1, SpecialFunction2::NONE);
}

TEST_CASE("TridentFunctions names the Trident F2s STATUS and WAIT with their codes of the TriCon microcode (TriConBody.mu SPECIAL FUNCTION 2 DEFINITIONS)") {
  CHECK((int) TridentFunctions::STATUS  == 010);
  CHECK((int) TridentFunctions::WAIT    == 014);
  CHECK((int) TridentFunctions::WAIT_15 == 015);
}

TEST_CASE("TridentFunctions STATUS ANDs the controller's status onto the BUS before the ALU, and any other microinstruction leaves the BUS as it is (TriConBody.mu STATUS, nSTATUS 'for Bus ANDing')") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  TridentController      controller(&scheduler, &wakeups);
  TridentOutputFunctions functions(&controller);
  controller.reset();
  CHECK(functions.busAND(withF2(TridentFunctions::STATUS))     == (NOT_ON_LINE | NOT_READY));
  CHECK(functions.busAND(withF2(SpecialFunction2::NONE))       == ALL_ONES);
  CHECK(functions.busAND(withF2(TridentFunctions::WAIT))       == ALL_ONES);
}

TEST_CASE("TridentFunctions WAIT, F2 14B or 15B, removes the output task's wakeup and modifies no NEXT, as WAIT 'IS IDENTICAL TO BLOCK' (TriConBody.mu)") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  Registers              registers;
  TridentController      controller(&scheduler, &wakeups);
  TridentOutputFunctions functions(&controller);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  CHECK(functions.executeF2(withF2(TridentFunctions::WAIT), 0, &registers) == 0);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  controller.startf(RUN_ENABLE_ON);
  CHECK(functions.executeF2(withF2(TridentFunctions::WAIT_15), 0, &registers) == 0);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
}

TEST_CASE("TridentOutputFunctions' BLOCK removes the output task's wakeup and TridentInputFunctions' the input task's (manual 2.4)") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  TridentController      controller(&scheduler, &wakeups);
  TridentOutputFunctions output(&controller);
  TridentInputFunctions  input(&controller);
  wakeups.assertWakeup(Task::TRIDENT_OUTPUT);
  wakeups.assertWakeup(Task::TRIDENT_INPUT);
  output.block();
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  CHECK(wakeups.hasWakeup(Task::TRIDENT_INPUT));
  input.block();
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_INPUT));
}

TEST_CASE("TridentFunctions emulate STATUS, WAIT, BLOCK and the RAM board's F1s and S registers of a RAM-related task, and refuse the F2s of the FIFOs not emulated yet and the F1s 14B to 17B the Trident does not define (TriConBody.mu; manual 8.1)") {
  Scheduler                    scheduler;
  PriorityEncoder              wakeups;
  TridentController            controller(&scheduler, &wakeups);
  const TridentOutputFunctions functions(&controller);
  CHECK(functions.isEmulated(withF2(TridentFunctions::STATUS)));
  CHECK(functions.isEmulated(withF2(TridentFunctions::WAIT)));
  CHECK(functions.isEmulated(withF2(TridentFunctions::WAIT_15)));
  CHECK(functions.isEmulated(withF1(SpecialFunction1::BLOCK)));
  CHECK(functions.isEmulated(withF1(RAMRelatedFunctions::SWMODE)));
  CHECK(functions.isEmulated(withF1(RAMRelatedFunctions::RMR)));
  CHECK(functions.isEmulated(microInstruction(BusSource::TASK_SPECIFIC_3, SpecialFunction1::NONE, SpecialFunction2::NONE)));
  CHECK(functions.isEmulated(microInstruction(BusSource::TASK_SPECIFIC_4, SpecialFunction1::NONE, SpecialFunction2::NONE)));
  CHECK_FALSE(functions.isEmulated(withF2(SpecialFunction2::TASK_SPECIFIC_11)));
  CHECK_FALSE(functions.isEmulated(withF2(SpecialFunction2::TASK_SPECIFIC_12)));
  CHECK_FALSE(functions.isEmulated(withF2(SpecialFunction2::TASK_SPECIFIC_13)));
  CHECK_FALSE(functions.isEmulated(withF2(SpecialFunction2::TASK_SPECIFIC_16)));
  CHECK_FALSE(functions.isEmulated(withF2(SpecialFunction2::TASK_SPECIFIC_17)));
  CHECK_FALSE(functions.isEmulated(withF1(SpecialFunction1::TASK_SPECIFIC_14)));
  CHECK_FALSE(functions.isEmulated(withF1(SpecialFunction1::TASK_SPECIFIC_17)));
}
