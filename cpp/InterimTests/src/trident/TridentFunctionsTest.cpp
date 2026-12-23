#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "cpu/RAMRelatedFunctions.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "disk/DiskRecord.hpp"
#include "disk/PackGeometry.hpp"
#include "fakes/AnswersOf.hpp"
#include "fakes/MicroWords.hpp"
#include "fakes/TridentPackFake.hpp"
#include "microcode/Task.hpp"
#include "timing/AltoTiming.hpp"
#include "timing/Scheduler.hpp"
#include "trident/TridentController.hpp"
#include "trident/TridentInputFunctions.hpp"
#include "trident/TridentOutputFunctions.hpp"


static const unsigned short RUN_ENABLE_ON = 040;
static const unsigned short ALL_ONES      = 0177777;
static const unsigned short NOT_ON_LINE   = 0004000;
static const unsigned short NOT_READY     = 0002000;
static const unsigned short NOT_SELECTED  = 0010000;
static const unsigned short HEAD_OVERFLOW = 0040000;
static const unsigned short SET_DRIVE     = 077400;
static const int            WORD_CYCLES   = 10;
static const int            SECTOR_CYCLES = 10894;
static const long long      CYCLE_NS         = 170;
static const unsigned short SET_CYLINDER     = 050000;
static const unsigned short SET_HEAD         = 030000;
static const unsigned short CONTROL          = 010000;
static const unsigned short READ             = 0100;

static MicroInstruction microInstruction(BusSource bs, SpecialFunction1 f1, SpecialFunction2 f2) {
  return MicroInstruction(MicroWords::bs(bs) | MicroWords::f1(f1) | MicroWords::f2(f2));
}

static MicroInstruction withF2(SpecialFunction2 f2) {
  return microInstruction(BusSource::READ_R, SpecialFunction1::NONE, f2);
}

static MicroInstruction withF1(SpecialFunction1 f1) {
  return microInstruction(BusSource::READ_R, f1, SpecialFunction2::NONE);
}

TEST_CASE("TridentFunctions names the Trident F2s STATUS, KTAG<-, KDTA<-, WAIT, RESET and EMPTY with their codes of the TriCon microcode (TriConBody.mu SPECIAL FUNCTION 2 DEFINITIONS)") {
  CHECK((int) TridentFunctions::STATUS  == 010);
  CHECK((int) TridentFunctions::WAIT    == 014);
  CHECK((int) TridentFunctions::WAIT_15 == 015);
  CHECK((int) TridentFunctions::KTAG    == 012);
  CHECK((int) TridentFunctions::KDTA    == 013);
  CHECK((int) TridentFunctions::RESET   == 016);
  CHECK((int) TridentFunctions::EMPTY   == 017);
}

TEST_CASE("TridentFunctions STATUS ANDs the controller's status onto the BUS before the ALU, and any other microinstruction leaves the BUS as it is (TriConBody.mu STATUS, nSTATUS 'for Bus ANDing')") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  TridentController      controller(&scheduler, &wakeups);
  TridentOutputFunctions functions(&controller);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  CHECK(AnswersOf::task(&functions, withF2(TridentFunctions::STATUS)).busAND()     == (NOT_ON_LINE | NOT_READY));
  CHECK(AnswersOf::task(&functions, withF2(SpecialFunction2::NONE)).busAND()       == ALL_ONES);
  CHECK(AnswersOf::task(&functions, withF2(TridentFunctions::WAIT)).busAND()       == ALL_ONES);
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

TEST_CASE("TridentFunctions emulate STATUS, KTAG<-, KDTA<-, WAIT, RESET, EMPTY, BLOCK and the RAM board's F1s and S registers of a RAM-related task, and refuse F2 11B and the F1s 14B to 17B the Trident does not define (TriConBody.mu; manual 8.1)") {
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
  CHECK(functions.isEmulated(withF2(TridentFunctions::KTAG)));
  CHECK(functions.isEmulated(withF2(TridentFunctions::KDTA)));
  CHECK(functions.isEmulated(withF2(TridentFunctions::RESET)));
  CHECK(functions.isEmulated(withF2(TridentFunctions::EMPTY)));
  CHECK_FALSE(functions.isEmulated(withF1(SpecialFunction1::TASK_SPECIFIC_14)));
  CHECK_FALSE(functions.isEmulated(withF1(SpecialFunction1::TASK_SPECIFIC_17)));
}

static void run(Scheduler& scheduler, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    scheduler.cycle();
  }
}

TEST_CASE("TridentFunctions KTAG<-, F2 12B, loads the BUS into the output FIFO as a tag, which the controller carries out (TriConBody.mu NEWDR 'KTAG_ M')") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  Registers              registers;
  TridentController      controller(&scheduler, &wakeups);
  TridentOutputFunctions functions(&controller);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  CHECK(functions.executeF2(withF2(TridentFunctions::KTAG), SET_DRIVE | 8, &registers) == 0);
  run(scheduler, WORD_CYCLES);
  CHECK((controller.status() & NOT_SELECTED) == NOT_SELECTED);
}

TEST_CASE("TridentFunctions KDTA<-, F2 13B, loads the BUS into the output FIFO as a data word: 13 words take the output task's wakeup away (TriConBody.mu 'KDTA_ LAST1')") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  Registers              registers;
  TridentController      controller(&scheduler, &wakeups);
  TridentOutputFunctions functions(&controller);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  for (int words = 1; words <= 12; words++) {
    functions.executeF2(withF2(TridentFunctions::KDTA), 0, &registers);
  }
  CHECK(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  functions.executeF2(withF2(TridentFunctions::KDTA), 0, &registers);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
}

TEST_CASE("TridentFunctions WAIT holds the output task's wakeup off till the sector pulse, so the KTAG<- after it does not wake it (TriConBody.mu NEWDR 'T_ 77400, WAIT ... KTAG_ M'; P2)") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  Registers              registers;
  TridentController      controller(&scheduler, &wakeups);
  TridentOutputFunctions functions(&controller);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  functions.executeF2(withF2(TridentFunctions::WAIT), 0, &registers);
  functions.executeF2(withF2(TridentFunctions::KTAG), SET_DRIVE, &registers);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
}

TEST_CASE("TridentFunctions EMPTY, F2 17B, takes the output task's wakeup away until the output FIFO empties ('WAITS FOR OUTPUT FIFO TO EMPTY', TriConBody.mu)") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  Registers              registers;
  TridentController      controller(&scheduler, &wakeups);
  TridentOutputFunctions functions(&controller);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  functions.executeF2(withF2(TridentFunctions::KTAG), SET_DRIVE, &registers);
  CHECK(functions.executeF2(withF2(TridentFunctions::EMPTY), 0, &registers) == 0);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  run(scheduler, WORD_CYCLES);
  CHECK(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
}

TEST_CASE("TridentFunctions RESET, F2 16B, clears the errors ('RESET INPUT FIFO & CLR ERRORS', TriConBody.mu)") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  Registers              registers;
  TridentPackFake        pack(PackGeometry::T80);
  TridentController      controller(&scheduler, &wakeups);
  TridentOutputFunctions functions(&controller);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.drive(0)->setHead(5);
  CHECK(functions.executeF2(withF2(TridentFunctions::RESET), 0, &registers) == 0);
  CHECK((controller.status() & HEAD_OVERFLOW) == 0);
}

static void runUntilWakeup(Scheduler& scheduler, const PriorityEncoder& wakeups) {
  while (!wakeups.hasWakeup(Task::TRIDENT_OUTPUT)) {
    scheduler.cycle();
  }
}

TEST_CASE("TridentFunctions take the TriCon microcode's drive select, seek and head select by hand: each WAIT and tag waits for a sector pulse, the seek's pulse comes once the drive is ready, and EMPTY with the FIFO empty goes on (TriConBody.mu NEWDR, SENDTRK, DCB+1L)") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  Registers              registers;
  TridentPackFake        pack(PackGeometry::T300);
  TridentController      controller(&scheduler, &wakeups);
  TridentOutputFunctions functions(&controller);
  controller.loadPack(1, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  functions.executeF2(withF2(TridentFunctions::WAIT), 0, &registers);
  functions.executeF2(withF2(TridentFunctions::KTAG), SET_DRIVE | 1, &registers);
  run(scheduler, WORD_CYCLES);
  CHECK_FALSE(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  runUntilWakeup(scheduler, wakeups);
  CHECK(AnswersOf::task(&functions, withF2(TridentFunctions::STATUS)).busAND() == 1);
  functions.executeF2(withF2(TridentFunctions::WAIT), 0, &registers);
  functions.executeF2(withF2(TridentFunctions::KTAG), SET_CYLINDER | 400, &registers);
  const long long seekStart = scheduler.cycles();
  runUntilWakeup(scheduler, wakeups);
  CHECK(scheduler.cycles() - seekStart > AltoTiming::schedulerNanoseconds(TridentDrive::seekNanoseconds(400)) / CYCLE_NS);
  CHECK(scheduler.cycles() - seekStart < AltoTiming::schedulerNanoseconds(TridentDrive::seekNanoseconds(400)) / CYCLE_NS + SECTOR_CYCLES);
  CHECK(controller.drive(1)->cylinder() == 400);
  functions.executeF2(withF2(TridentFunctions::EMPTY), 0, &registers);
  CHECK(wakeups.hasWakeup(Task::TRIDENT_OUTPUT));
  functions.executeF2(withF2(TridentFunctions::KTAG), SET_HEAD | 18, &registers);
  run(scheduler, WORD_CYCLES);
  CHECK(controller.drive(1)->head() == 18);
  CHECK((AnswersOf::task(&functions, withF2(TridentFunctions::STATUS)).busAND() & ~017) == 0);
}

TEST_CASE("TridentFunctions _KDTA, F2 6 (MD<-) with BS 2, ANDs a word taken from the input FIFO onto the BUS, once a microinstruction; MD<- with another bus source leaves the FIFO alone (TriConBody.mu '\"MD_ KDTA\" READS A DATA WORD F2 = 06,BUS = 2'; ContrAlto 2)") {
  Scheduler              scheduler;
  PriorityEncoder        wakeups;
  TridentPackFake        pack(PackGeometry::T80);
  TridentController      controller(&scheduler, &wakeups);
  TridentInputFunctions  functions(&controller);
  pack.write(0, 0, 1, DiskRecord::HEADER, 0, 0123);
  pack.write(0, 0, 1, DiskRecord::HEADER, 1, 0456);
  controller.loadPack(0, &pack);
  controller.reset();
  controller.startf(RUN_ENABLE_ON);
  controller.loadTag(CONTROL | READ);
  controller.loadData(3);
  run(scheduler, (TridentController::FIRST_READ_GAP_WORDS + 9) * WORD_CYCLES);
  CHECK(AnswersOf::task(&functions, microInstruction(BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::LOAD_MD)).busAND() == ALL_ONES);
  CHECK(AnswersOf::task(&functions, microInstruction(BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::LOAD_MD)).busAND()   == 0123);
  CHECK(AnswersOf::task(&functions, microInstruction(BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::LOAD_MD)).busAND()   == 0456);
  CHECK(controller.inputCount() == 4);
}
