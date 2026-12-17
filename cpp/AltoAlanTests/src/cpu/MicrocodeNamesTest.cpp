#include "doctest.h"

#include "cpu/MicrocodeNames.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/Task.hpp"


TEST_CASE("MicrocodeNames names the standard tasks as manual appendix D does, and the unused task numbers as unused") {
  CHECK(MicrocodeNames::task(Task::EMULATOR)  == "emulator");
  CHECK(MicrocodeNames::task(Task::KSEC)      == "KSEC");
  CHECK(MicrocodeNames::task(Task::ETHER)     == "ETHER");
  CHECK(MicrocodeNames::task(Task::MRT)       == "MRT");
  CHECK(MicrocodeNames::task(Task::DWT)       == "DWT");
  CHECK(MicrocodeNames::task(Task::CURT)      == "CURT");
  CHECK(MicrocodeNames::task(Task::DHT)       == "DHT");
  CHECK(MicrocodeNames::task(Task::DVT)       == "DVT");
  CHECK(MicrocodeNames::task(Task::PART)      == "PART");
  CHECK(MicrocodeNames::task(Task::KWD)       == "KWD");
  CHECK(MicrocodeNames::task(Task::UNUSED_1)  == "unused");
  CHECK(MicrocodeNames::task(Task::UNUSED_17) == "unused");
}

TEST_CASE("MicrocodeNames names the emulator F1s as manual 2.1, 8.1 and appendix A do, writing <- for the arrow, and the unused F1 14 in octal") {
  CHECK(MicrocodeNames::f1(Task::EMULATOR, SpecialFunction1::TASK_SPECIFIC_10) == "SWMODE");
  CHECK(MicrocodeNames::f1(Task::EMULATOR, SpecialFunction1::TASK_SPECIFIC_11) == "WRTRAM");
  CHECK(MicrocodeNames::f1(Task::EMULATOR, SpecialFunction1::TASK_SPECIFIC_12) == "RDRAM");
  CHECK(MicrocodeNames::f1(Task::EMULATOR, SpecialFunction1::TASK_SPECIFIC_13) == "RMR<-");
  CHECK(MicrocodeNames::f1(Task::EMULATOR, SpecialFunction1::TASK_SPECIFIC_14) == "14");
  CHECK(MicrocodeNames::f1(Task::EMULATOR, SpecialFunction1::TASK_SPECIFIC_15) == "ESRB<-");
  CHECK(MicrocodeNames::f1(Task::EMULATOR, SpecialFunction1::TASK_SPECIFIC_16) == "RSNF");
  CHECK(MicrocodeNames::f1(Task::EMULATOR, SpecialFunction1::TASK_SPECIFIC_17) == "STARTF");
}

TEST_CASE("MicrocodeNames names the disk F1s of KSEC and KWD as manual 6.1 does, and their undefined F1 10 in octal") {
  const Task diskTasks[2] = {Task::KSEC, Task::KWD};
  for (const Task task : diskTasks) {
    CHECK(MicrocodeNames::f1(task, SpecialFunction1::TASK_SPECIFIC_10) == "10");
    CHECK(MicrocodeNames::f1(task, SpecialFunction1::TASK_SPECIFIC_11) == "STROBE");
    CHECK(MicrocodeNames::f1(task, SpecialFunction1::TASK_SPECIFIC_12) == "KSTAT<-");
    CHECK(MicrocodeNames::f1(task, SpecialFunction1::TASK_SPECIFIC_13) == "INCRECNO");
    CHECK(MicrocodeNames::f1(task, SpecialFunction1::TASK_SPECIFIC_14) == "CLRSTAT");
    CHECK(MicrocodeNames::f1(task, SpecialFunction1::TASK_SPECIFIC_15) == "KCOMM<-");
    CHECK(MicrocodeNames::f1(task, SpecialFunction1::TASK_SPECIFIC_16) == "KADR<-");
    CHECK(MicrocodeNames::f1(task, SpecialFunction1::TASK_SPECIFIC_17) == "KDATA<-");
  }
}

TEST_CASE("MicrocodeNames names the Ethernet F1s as the Ethernet microcode does, and the F1s the ETHER task does not define in octal") {
  CHECK(MicrocodeNames::f1(Task::ETHER, SpecialFunction1::TASK_SPECIFIC_12) == "12");
  CHECK(MicrocodeNames::f1(Task::ETHER, SpecialFunction1::TASK_SPECIFIC_13) == "EILFCT");
  CHECK(MicrocodeNames::f1(Task::ETHER, SpecialFunction1::TASK_SPECIFIC_14) == "EPFCT");
  CHECK(MicrocodeNames::f1(Task::ETHER, SpecialFunction1::TASK_SPECIFIC_15) == "EWFCT");
  CHECK(MicrocodeNames::f1(Task::ETHER, SpecialFunction1::TASK_SPECIFIC_16) == "16");
}

TEST_CASE("MicrocodeNames names in octal the task-specific F1s of the tasks that define none: the display tasks, MRT, PART and the unused ones") {
  CHECK(MicrocodeNames::f1(Task::DWT,       SpecialFunction1::TASK_SPECIFIC_10) == "10");
  CHECK(MicrocodeNames::f1(Task::MRT,       SpecialFunction1::TASK_SPECIFIC_13) == "13");
  CHECK(MicrocodeNames::f1(Task::PART,      SpecialFunction1::TASK_SPECIFIC_16) == "16");
  CHECK(MicrocodeNames::f1(Task::UNUSED_17, SpecialFunction1::TASK_SPECIFIC_17) == "17");
}

TEST_CASE("MicrocodeNames names BLOCK, the standard F1 3, in every task (manual 2.4)") {
  CHECK(MicrocodeNames::f1(Task::EMULATOR, SpecialFunction1::BLOCK) == "BLOCK");
  CHECK(MicrocodeNames::f1(Task::KSEC,     SpecialFunction1::BLOCK) == "BLOCK");
}
