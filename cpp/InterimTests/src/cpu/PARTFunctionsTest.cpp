#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/PARTFunctions.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "cpu/PriorityEncoderPARTWakeup.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "fakes/IOAreaFake.hpp"
#include "fakes/MicroWords.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"


static IOAreaFake NO_DEVICES;

static MicroInstruction instruction(BusSource bs, SpecialFunction1 f1, SpecialFunction2 f2) {
  return MicroInstruction(MicroWords::bs(bs) | MicroWords::f1(f1) | MicroWords::f2(f2));
}

TEST_CASE("PriorityEncoderPARTWakeup wakes the parity task, 15B, when the memory sets WAKEPART, and PARTFunctions drops the wakeup only when the task runs, not on BLOCK nor on a store to MESR (manual appendix D; AIM 217173G sheet 11, S' = PARTAC')") {
  const int                 mecr           = 0177026;
  const int                 mesr           = 0177025;
  const unsigned short      doubleBitWakes = 0177773;
  const int                 address        = 01234;
  const unsigned short      word           = 0123456;
  const unsigned short      bits5And6      = 0003000;
  const bool                normal         = false;
  const bool                notRefresh     = false;
  PriorityEncoder           wakeups;
  PriorityEncoderPARTWakeup wakePART(&wakeups);
  PARTFunctions             part(&wakeups);
  XMMainMemory              memory(&NO_DEVICES);
  memory.connectPARTWakeup(&wakePART);
  memory.write(mecr, doubleBitWakes);
  memory.write(address, word);
  memory.boards()->write(address, word ^ bits5And6);
  memory.reference(address, Task::EMULATOR, normal, notRefresh);
  memory.clockWAKEPART();
  CHECK(wakeups.hasWakeup(Task::PART));
  memory.write(mesr, 0);
  CHECK(wakeups.hasWakeup(Task::PART));
  part.block();
  CHECK(wakeups.hasWakeup(Task::PART));
  part.switchedTo();
  CHECK(!wakeups.hasWakeup(Task::PART));
}

TEST_CASE("PARTFunctions drops a wakeup the memory sets while the parity task runs, at the next microinstruction it executes, as PARTAC' holds WAKEPART reset (AIM 217173E sheet 10 A33 R' = PARTAC')") {
  PriorityEncoder           wakeups;
  PriorityEncoderPARTWakeup wakePART(&wakeups);
  PARTFunctions             part(&wakeups);
  part.switchedTo();
  wakePART.wakePART();
  CHECK(wakeups.hasWakeup(Task::PART));
  part.executing();
  CHECK(!wakeups.hasWakeup(Task::PART));
}

TEST_CASE("PARTFunctions runs the task-specific bus sources, F1s and F2s, which the parity task does not define, as nothing, as no board decodes them with PARTAC': the AIM uses PARTAC' only to hold WAKEPART reset, and the boards that drive BS 3 and 4 or decode F1 and F2 10B-17B do so only for their own tasks (manual appendix D; AIM 217173G sheet 11 a33b; 216389H sheet 17 A57, A3; 216323E sheet 6, sheet 8 @40; 218094B sheet 13), where Interim halted: the bus is left undriven, all ones, F1 does nothing and F2 ORs nothing onto NEXT") {
  const unsigned short allOnes = 0177777;
  const int            none    = 0;
  PriorityEncoder      wakeups;
  Registers            registers;
  PARTFunctions        part(&wakeups);
  CHECK(part.isEmulated(instruction(BusSource::TASK_SPECIFIC_3, SpecialFunction1::TASK_SPECIFIC_10, SpecialFunction2::TASK_SPECIFIC_10)));
  CHECK(part.isEmulated(instruction(BusSource::TASK_SPECIFIC_4, SpecialFunction1::TASK_SPECIFIC_17, SpecialFunction2::TASK_SPECIFIC_17)));
  CHECK(part.executeBS(instruction(BusSource::TASK_SPECIFIC_3, SpecialFunction1::NONE, SpecialFunction2::NONE), &registers) == allOnes);
  CHECK(part.executeBS(instruction(BusSource::TASK_SPECIFIC_4, SpecialFunction1::NONE, SpecialFunction2::NONE), &registers) == allOnes);
  part.executeF1(SpecialFunction1::TASK_SPECIFIC_10, allOnes);
  CHECK(part.executeF2(instruction(BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::TASK_SPECIFIC_10), allOnes, &registers) == none);
  CHECK(part.executeF2(instruction(BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::TASK_SPECIFIC_17), allOnes, &registers) == none);
}
