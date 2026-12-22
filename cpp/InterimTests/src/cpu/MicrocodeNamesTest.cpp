#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/MicrocodeNames.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "microcode/Task.hpp"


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
  CHECK(MicrocodeNames::task(Task::UNUSED_2)  == "unused");
  CHECK(MicrocodeNames::task(Task::UNUSED_6)  == "unused");
}

TEST_CASE("MicrocodeNames names the Trident tasks TRIDENT OUT and TRIDENT IN, for the microcode's TASK 03 - SERVICE OF OUTPUT FIFO and TASK 17 - SERVICE OF INPUT FIFO, as PARC gave them no mnemonic") {
  CHECK(MicrocodeNames::task(Task::TRIDENT_OUTPUT) == "TRIDENT OUT");
  CHECK(MicrocodeNames::task(Task::TRIDENT_INPUT)  == "TRIDENT IN");
}

TEST_CASE("MicrocodeNames names the Orbit task ORBIT, task 1 of manual appendix J") {
  CHECK(MicrocodeNames::task(Task::ORBIT) == "ORBIT");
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

TEST_CASE("MicrocodeNames names in octal the task-specific F1s of the tasks that define none: the display tasks, MRT, PART, the Trident tasks and the unused ones") {
  CHECK(MicrocodeNames::f1(Task::DWT,           SpecialFunction1::TASK_SPECIFIC_10) == "10");
  CHECK(MicrocodeNames::f1(Task::MRT,           SpecialFunction1::TASK_SPECIFIC_13) == "13");
  CHECK(MicrocodeNames::f1(Task::PART,          SpecialFunction1::TASK_SPECIFIC_16) == "16");
  CHECK(MicrocodeNames::f1(Task::TRIDENT_INPUT, SpecialFunction1::TASK_SPECIFIC_17) == "17");
}

TEST_CASE("MicrocodeNames names BLOCK, the standard F1 3, in every task (manual 2.4)") {
  CHECK(MicrocodeNames::f1(Task::EMULATOR, SpecialFunction1::BLOCK) == "BLOCK");
  CHECK(MicrocodeNames::f1(Task::KSEC,     SpecialFunction1::BLOCK) == "BLOCK");
}

TEST_CASE("MicrocodeNames names the emulator F2s as manual 3.4 and appendix A do, and the unused F2 17 in octal") {
  CHECK(MicrocodeNames::f2(Task::EMULATOR, SpecialFunction2::TASK_SPECIFIC_10) == "BUSODD");
  CHECK(MicrocodeNames::f2(Task::EMULATOR, SpecialFunction2::TASK_SPECIFIC_11) == "MAGIC");
  CHECK(MicrocodeNames::f2(Task::EMULATOR, SpecialFunction2::TASK_SPECIFIC_12) == "DNS<-");
  CHECK(MicrocodeNames::f2(Task::EMULATOR, SpecialFunction2::TASK_SPECIFIC_13) == "ACDEST");
  CHECK(MicrocodeNames::f2(Task::EMULATOR, SpecialFunction2::TASK_SPECIFIC_14) == "IR<-");
  CHECK(MicrocodeNames::f2(Task::EMULATOR, SpecialFunction2::TASK_SPECIFIC_15) == "IDISP");
  CHECK(MicrocodeNames::f2(Task::EMULATOR, SpecialFunction2::TASK_SPECIFIC_16) == "ACSOURCE");
  CHECK(MicrocodeNames::f2(Task::EMULATOR, SpecialFunction2::TASK_SPECIFIC_17) == "17");
}

TEST_CASE("MicrocodeNames names the disk F2s of KSEC and KWD as manual 6.1 does, and their undefined F2 17 in octal") {
  const Task diskTasks[2] = {Task::KSEC, Task::KWD};
  for (const Task task : diskTasks) {
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_10) == "INIT");
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_11) == "RWC");
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_12) == "RECNO");
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_13) == "XFRDAT");
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_14) == "SWRNRDY");
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_15) == "NFER");
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_16) == "STROBON");
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_17) == "17");
  }
}

TEST_CASE("MicrocodeNames names the Ethernet F2s as the Ethernet microcode does, and the undefined F2 17 in octal") {
  CHECK(MicrocodeNames::f2(Task::ETHER, SpecialFunction2::TASK_SPECIFIC_10) == "EODFCT");
  CHECK(MicrocodeNames::f2(Task::ETHER, SpecialFunction2::TASK_SPECIFIC_11) == "EOSFCT");
  CHECK(MicrocodeNames::f2(Task::ETHER, SpecialFunction2::TASK_SPECIFIC_12) == "ERBFCT");
  CHECK(MicrocodeNames::f2(Task::ETHER, SpecialFunction2::TASK_SPECIFIC_13) == "EEFCT");
  CHECK(MicrocodeNames::f2(Task::ETHER, SpecialFunction2::TASK_SPECIFIC_14) == "EBFCT");
  CHECK(MicrocodeNames::f2(Task::ETHER, SpecialFunction2::TASK_SPECIFIC_15) == "ECBFCT");
  CHECK(MicrocodeNames::f2(Task::ETHER, SpecialFunction2::TASK_SPECIFIC_16) == "EISFCT");
  CHECK(MicrocodeNames::f2(Task::ETHER, SpecialFunction2::TASK_SPECIFIC_17) == "17");
}

TEST_CASE("MicrocodeNames names the display tasks' F2s as manual appendix A does: DDR<- for DWT, XPREG<- and CSR<- for CURT, EVENFIELD and SETMODE for DHT, EVENFIELD for DVT; the others in octal") {
  CHECK(MicrocodeNames::f2(Task::DWT,  SpecialFunction2::TASK_SPECIFIC_10) == "DDR<-");
  CHECK(MicrocodeNames::f2(Task::DWT,  SpecialFunction2::TASK_SPECIFIC_11) == "11");
  CHECK(MicrocodeNames::f2(Task::CURT, SpecialFunction2::TASK_SPECIFIC_10) == "XPREG<-");
  CHECK(MicrocodeNames::f2(Task::CURT, SpecialFunction2::TASK_SPECIFIC_11) == "CSR<-");
  CHECK(MicrocodeNames::f2(Task::CURT, SpecialFunction2::TASK_SPECIFIC_12) == "12");
  CHECK(MicrocodeNames::f2(Task::DHT,  SpecialFunction2::TASK_SPECIFIC_10) == "EVENFIELD");
  CHECK(MicrocodeNames::f2(Task::DHT,  SpecialFunction2::TASK_SPECIFIC_11) == "SETMODE");
  CHECK(MicrocodeNames::f2(Task::DHT,  SpecialFunction2::TASK_SPECIFIC_12) == "12");
  CHECK(MicrocodeNames::f2(Task::DVT,  SpecialFunction2::TASK_SPECIFIC_10) == "EVENFIELD");
  CHECK(MicrocodeNames::f2(Task::DVT,  SpecialFunction2::TASK_SPECIFIC_11) == "11");
}

TEST_CASE("MicrocodeNames names the Trident F2s of both Trident tasks as the TriCon microcode does, writing <- for the arrow, and the unused F2 11 in octal") {
  const Task tridentTasks[2] = {Task::TRIDENT_OUTPUT, Task::TRIDENT_INPUT};
  for (const Task task : tridentTasks) {
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_10) == "STATUS");
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_11) == "11");
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_12) == "KTAG<-");
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_13) == "KDTA<-");
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_14) == "WAIT");
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_15) == "WAIT");
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_16) == "RESET");
    CHECK(MicrocodeNames::f2(task, SpecialFunction2::TASK_SPECIFIC_17) == "EMPTY");
  }
}

TEST_CASE("MicrocodeNames names in octal the task-specific F2s of the tasks that define none: MRT, PART and the unused ones") {
  CHECK(MicrocodeNames::f2(Task::MRT,      SpecialFunction2::TASK_SPECIFIC_10) == "10");
  CHECK(MicrocodeNames::f2(Task::PART,     SpecialFunction2::TASK_SPECIFIC_14) == "14");
  CHECK(MicrocodeNames::f2(Task::UNUSED_2, SpecialFunction2::TASK_SPECIFIC_17) == "17");
}

TEST_CASE("MicrocodeNames names the task-specific bus sources: <-SLOCATION and SLOCATION<- of the emulator (manual 8.4), <-KSTAT and <-KDATA of the disk tasks (manual 6.1), EIDFCT of the Ethernet task; the others in octal") {
  CHECK(MicrocodeNames::bs(Task::EMULATOR, BusSource::TASK_SPECIFIC_3) == "<-SLOCATION");
  CHECK(MicrocodeNames::bs(Task::EMULATOR, BusSource::TASK_SPECIFIC_4) == "SLOCATION<-");
  CHECK(MicrocodeNames::bs(Task::KSEC,     BusSource::TASK_SPECIFIC_3) == "<-KSTAT");
  CHECK(MicrocodeNames::bs(Task::KWD,      BusSource::TASK_SPECIFIC_4) == "<-KDATA");
  CHECK(MicrocodeNames::bs(Task::ETHER,    BusSource::TASK_SPECIFIC_3) == "3");
  CHECK(MicrocodeNames::bs(Task::ETHER,    BusSource::TASK_SPECIFIC_4) == "EIDFCT");
  CHECK(MicrocodeNames::bs(Task::DWT,      BusSource::TASK_SPECIFIC_3) == "3");
  CHECK(MicrocodeNames::bs(Task::UNUSED_5, BusSource::TASK_SPECIFIC_4) == "4");
}
