#include "doctest.h"

#include "cpu/ControlRAM.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/MicroInstructionBanks.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/ThreeKRAMConfiguration.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotCopy.hpp"


static const OneKRAMConfiguration   ONE_K_RAM;
static const ThreeKRAMConfiguration THREE_K_RAM;
static const unsigned short         NO_FUNCTION_HIGH = 010;
static const unsigned short         ROM_LOW          = 0100111;
static const unsigned short         RAM_LOW          = 0100222;
static const int                    ROM_NEXT         = 0111;
static const int                    RAM_NEXT         = 0222;
static const int                    TASKS            = 16;
static const int                    ANY_NEXT         = 0;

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
    const MicroInstructionBank expected = (Task) task == Task::EMULATOR || (Task) task == Task::TRIDENT_INPUT ? MicroInstructionBank::RAM0 : MicroInstructionBank::ROM0;
    CHECK(banks.bank((Task) task) == expected);
  }
  CHECK(banks.resetModeRegister() == allOnes);
}

TEST_CASE("MicroInstructionBanks reads RAM1 and RAM2 from the control RAM's second and third 1K words, where SWMODE takes the task in the 3K RAM configuration (manual 8.2, 8.4)") {
  const unsigned short ram1Address        = 010000;
  const unsigned short ram2Address        = 020000;
  const unsigned short ram1Low            = 0100333;
  const unsigned short ram2Low            = 0100444;
  const int            ram1Next           = 0333;
  const int            ram2Next           = 0444;
  const int            next1Set           = 0400;
  const int            next1ClearNext2Set = 0200;
  ControlRAM           rom0(&ONE_K_RAM);
  ControlRAM           ram(&THREE_K_RAM);
  ram.loadAddress(ram1Address);
  ram.write(NO_FUNCTION_HIGH, ram1Low);
  ram.loadAddress(ram2Address);
  ram.write(NO_FUNCTION_HIGH, ram2Low);
  MicroInstructionBanks banks(&rom0, &ram, &THREE_K_RAM);
  banks.switchMode(Task::EMULATOR, next1Set);
  CHECK(banks.bank(Task::EMULATOR) == MicroInstructionBank::RAM1);
  CHECK(banks.read(Task::EMULATOR, 0).next() == ram1Next);
  banks.switchMode(Task::EMULATOR, next1ClearNext2Set);
  CHECK(banks.bank(Task::EMULATOR) == MicroInstructionBank::RAM2);
  CHECK(banks.read(Task::EMULATOR, 0).next() == ram2Next);
}

TEST_CASE("MicroInstructionBanks restored from a snapshot has each task in the bank it was saved in, and the reset mode register as saved") {
  const unsigned short  resetMode = 0123456;
  ControlRAM            rom0(&ONE_K_RAM);
  ControlRAM            ram(&THREE_K_RAM);
  MicroInstructionBanks saved(&rom0, &ram, &THREE_K_RAM);
  saved.switchMode(Task::EMULATOR, ANY_NEXT);
  saved.switchMode(Task::DWT, ANY_NEXT);
  saved.loadResetModeRegister(resetMode);
  MicroInstructionBanks restored(&rom0, &ram, &THREE_K_RAM);
  SnapshotCopy::copy(saved, &restored);
  for (int task = 0; task < TASKS; task++) {
    CHECK(restored.bank((Task) task) == saved.bank((Task) task));
  }
  CHECK(restored.bank(Task::EMULATOR) != MicroInstructionBank::ROM0);
  CHECK(restored.resetModeRegister() == resetMode);
}
