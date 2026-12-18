#include "doctest.h"

#include "cpu/ControlRAM.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/MicroInstructionBanks.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/Task.hpp"


static const OneKRAMConfiguration ONE_K_RAM;
static const unsigned short       NO_FUNCTION_HIGH = 010;
static const unsigned short       ROM_LOW          = 0100111;
static const unsigned short       RAM_LOW          = 0100222;
static const int                  ROM_NEXT         = 0111;
static const int                  RAM_NEXT         = 0222;
static const int                  TASKS            = 16;
static const int                  ANY_NEXT         = 0;

TEST_CASE("MicroInstructionBanks starts every task in ROM0, as the reset mode register's all ones do after power-up (manual 8.4)") {
  ControlRAM                  rom0(&ONE_K_RAM);
  ControlRAM                  ram0(&ONE_K_RAM);
  rom0.write(NO_FUNCTION_HIGH, ROM_LOW);
  const MicroInstructionBanks banks(&rom0, &ram0, &ONE_K_RAM);
  for (int task = 0; task < TASKS; task++) {
    CHECK(banks.bank((Task) task) == MicroInstructionBank::ROM0);
    CHECK(banks.read((Task) task, 0).next() == ROM_NEXT);
  }
}

TEST_CASE("MicroInstructionBanks SWMODE moves the task from ROM0 to RAM0 and back in the 1K RAM configuration, the manual's first table, leaving the other tasks in their bank (manual 8.4)") {
  ControlRAM            rom0(&ONE_K_RAM);
  ControlRAM            ram0(&ONE_K_RAM);
  rom0.write(NO_FUNCTION_HIGH, ROM_LOW);
  ram0.write(NO_FUNCTION_HIGH, RAM_LOW);
  MicroInstructionBanks banks(&rom0, &ram0, &ONE_K_RAM);
  banks.switchMode(Task::EMULATOR, ANY_NEXT);
  CHECK(banks.bank(Task::EMULATOR) == MicroInstructionBank::RAM0);
  CHECK(banks.read(Task::EMULATOR, 0).next() == RAM_NEXT);
  CHECK(banks.bank(Task::KSEC) == MicroInstructionBank::ROM0);
  CHECK(banks.read(Task::KSEC, 0).next() == ROM_NEXT);
  banks.switchMode(Task::EMULATOR, ANY_NEXT);
  CHECK(banks.bank(Task::EMULATOR) == MicroInstructionBank::ROM0);
  CHECK(banks.read(Task::EMULATOR, 0).next() == ROM_NEXT);
}

TEST_CASE("MicroInstructionBanks holds the reset mode register, all ones after power-up (manual 8.4)") {
  const unsigned short        allOnes = 0177777;
  ControlRAM                  rom0(&ONE_K_RAM);
  ControlRAM                  ram0(&ONE_K_RAM);
  const MicroInstructionBanks banks(&rom0, &ram0, &ONE_K_RAM);
  CHECK(banks.resetModeRegister() == allOnes);
}

TEST_CASE("MicroInstructionBanks RMR<- loads the reset mode register, leaving every task in its bank until the next reset (manual 8.4)") {
  const unsigned short  emulatorInRAM0 = 0177776;
  ControlRAM            rom0(&ONE_K_RAM);
  ControlRAM            ram0(&ONE_K_RAM);
  MicroInstructionBanks banks(&rom0, &ram0, &ONE_K_RAM);
  banks.loadResetModeRegister(emulatorInRAM0);
  CHECK(banks.resetModeRegister() == emulatorInRAM0);
  CHECK(banks.bank(Task::EMULATOR) == MicroInstructionBank::ROM0);
}

TEST_CASE("MicroInstructionBanks reset starts each task in ROM0 if its bit of the reset mode register is 1, in RAM0 if it is 0, the low-order bit for task 0 and the high-order bit for task 15, and sets the register back to all ones (manual 8.4)") {
  const unsigned short  allOnes           = 0177777;
  const unsigned short  tasks0And17InRAM0 = 0077776;
  ControlRAM            rom0(&ONE_K_RAM);
  ControlRAM            ram0(&ONE_K_RAM);
  MicroInstructionBanks banks(&rom0, &ram0, &ONE_K_RAM);
  banks.switchMode(Task::KSEC, ANY_NEXT);
  banks.loadResetModeRegister(tasks0And17InRAM0);
  banks.reset();
  for (int task = 0; task < TASKS; task++) {
    const MicroInstructionBank expected = (Task) task == Task::EMULATOR || (Task) task == Task::UNUSED_17 ? MicroInstructionBank::RAM0 : MicroInstructionBank::ROM0;
    CHECK(banks.bank((Task) task) == expected);
  }
  CHECK(banks.resetModeRegister() == allOnes);
}
