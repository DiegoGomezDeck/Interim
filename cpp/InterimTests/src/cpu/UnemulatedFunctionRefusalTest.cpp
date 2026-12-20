#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/EmulatorFunctions.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/NoDispatchPROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/SRegisterFunctions.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "cpu/UnemulatedFunctionRefusal.hpp"
#include "cpu/UnemulatedFunctions.hpp"
#include "microcode/Task.hpp"


static const OneKRAMConfiguration ONE_K_RAM;
static const NoDispatchPROM       NO_DISPATCH_PROM;
static const int                  BS_OFFSET = 20;
static const int                  F1_OFFSET = 16;
static const int                  F2_OFFSET = 12;

static MicroInstruction microInstruction(BusSource bs, SpecialFunction1 f1, SpecialFunction2 f2) {
  return MicroInstruction((unsigned int) bs << BS_OFFSET | (unsigned int) f1 << F1_OFFSET | (unsigned int) f2 << F2_OFFSET);
}

TEST_CASE("UnemulatedFunctionRefusal names the task in octal and by name, the mpc in octal, and the refused F1 by its manual name for the task") {
  SRegisterFunctions              sRegisters(&ONE_K_RAM);
  const EmulatorFunctions         emulator(&sRegisters, &NO_DISPATCH_PROM);
  const UnemulatedFunctionRefusal refusal(&emulator, Task::EMULATOR, 01061);
  CHECK(refusal.message(microInstruction(BusSource::NONE, SpecialFunction1::TASK_SPECIFIC_14, SpecialFunction2::NONE)) == "task 0 (emulator) mpc 1061: F1 14 not emulated yet");
}

TEST_CASE("UnemulatedFunctionRefusal names BLOCK as the refused F1 of a task that cannot block") {
  SRegisterFunctions              sRegisters(&ONE_K_RAM);
  const EmulatorFunctions         emulator(&sRegisters, &NO_DISPATCH_PROM);
  const UnemulatedFunctionRefusal refusal(&emulator, Task::EMULATOR, 0);
  CHECK(refusal.message(microInstruction(BusSource::NONE, SpecialFunction1::BLOCK, SpecialFunction2::NONE)) == "task 0 (emulator) mpc 0: F1 BLOCK not emulated yet");
}

TEST_CASE("UnemulatedFunctionRefusal names a task-specific function the manual does not name by its code in octal") {
  SRegisterFunctions              sRegisters(&ONE_K_RAM);
  const EmulatorFunctions         emulator(&sRegisters, &NO_DISPATCH_PROM);
  const UnemulatedFunctionRefusal refusal(&emulator, Task::EMULATOR, 0777);
  CHECK(refusal.message(microInstruction(BusSource::NONE, SpecialFunction1::NONE, SpecialFunction2::TASK_SPECIFIC_17)) == "task 0 (emulator) mpc 777: F2 17 not emulated yet");
}

TEST_CASE("UnemulatedFunctionRefusal names the refused bus source of a task whose device is not emulated") {
  const UnemulatedFunctions       unemulated;
  const UnemulatedFunctionRefusal refusal(&unemulated, Task::KWD, 0100);
  CHECK(refusal.message(microInstruction(BusSource::TASK_SPECIFIC_4, SpecialFunction1::NONE, SpecialFunction2::NONE)) == "task 16 (KWD) mpc 100: BS <-KDATA not emulated yet");
}

TEST_CASE("UnemulatedFunctionRefusal names every refused field of the microinstruction, in the order BS, F1, F2") {
  const UnemulatedFunctions       unemulated;
  const UnemulatedFunctionRefusal refusal(&unemulated, Task::ETHER, 2);
  CHECK(refusal.message(microInstruction(BusSource::TASK_SPECIFIC_4, SpecialFunction1::TASK_SPECIFIC_13, SpecialFunction2::TASK_SPECIFIC_10)) == "task 7 (ETHER) mpc 2: BS EIDFCT, F1 EILFCT, F2 EODFCT not emulated yet");
}

TEST_CASE("UnemulatedFunctionRefusal leaves out BS 3 and 4 when F1 or F2 reads a constant: then they are no task-specific bus source (manual 2.1)") {
  const UnemulatedFunctions       unemulated;
  const UnemulatedFunctionRefusal refusal(&unemulated, Task::UNUSED_1, 3);
  CHECK(refusal.message(microInstruction(BusSource::TASK_SPECIFIC_3, SpecialFunction1::CONSTANT, SpecialFunction2::TASK_SPECIFIC_17)) == "task 1 (unused) mpc 3: F2 17 not emulated yet");
}
