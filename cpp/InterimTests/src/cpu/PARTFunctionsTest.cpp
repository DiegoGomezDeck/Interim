#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/PARTFunctions.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "cpu/PriorityEncoderPARTWakeup.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "fakes/IOAreaFake.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"


static IOAreaFake NO_DEVICES;

static MicroInstruction instruction(BusSource bs, SpecialFunction1 f1, SpecialFunction2 f2) {
  return MicroInstruction(((unsigned int) bs << 20) | ((unsigned int) f1 << 16) | ((unsigned int) f2 << 12));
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

TEST_CASE("PARTFunctions has no task-specific bus source, F1 or F2, so it emulates the standard ones and BLOCK, and refuses the rest (manual appendix D: PART, no task-specific functions)") {
  PriorityEncoder wakeups;
  PARTFunctions   part(&wakeups);
  CHECK(part.isEmulated(instruction(BusSource::READ_MD, SpecialFunction1::LOAD_MAR, SpecialFunction2::LOAD_MD)));
  CHECK(part.isEmulated(instruction(BusSource::READ_R, SpecialFunction1::BLOCK, SpecialFunction2::NONE)));
  CHECK(!part.isEmulated(instruction(BusSource::TASK_SPECIFIC_3, SpecialFunction1::NONE, SpecialFunction2::NONE)));
  CHECK(!part.isEmulated(instruction(BusSource::READ_R, SpecialFunction1::TASK_SPECIFIC_10, SpecialFunction2::NONE)));
  CHECK(!part.isEmulated(instruction(BusSource::READ_R, SpecialFunction1::NONE, SpecialFunction2::TASK_SPECIFIC_10)));
}
