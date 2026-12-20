#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SRegisterFunctions.hpp"
#include "cpu/ThreeKRAMConfiguration.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotCopy.hpp"


static const OneKRAMConfiguration   ONE_K_RAM;
static const ThreeKRAMConfiguration THREE_K_RAM;
static const int                    RSEL_OFFSET = 27;
static const int                    BS_OFFSET   = 20;
static const int                    LREG        = 0;
static const int                    S5          = 5;
static const unsigned short         BANK_7      = 016;
static const unsigned short         BANK_3      = 006;
static const unsigned short         BANK_0      = 0177761;

static MicroInstruction sInstruction(int rsel, BusSource bs) {
  return MicroInstruction((unsigned int) rsel << RSEL_OFFSET | (unsigned int) bs << BS_OFFSET);
}


TEST_CASE("SRegisterFunctions names the task-specific bus sources of a RAM-related task, the S registers of the RAM board, with their codes of manual 8.4 and appendix A") {
  CHECK((int) SRegisterFunctions::READ_SLOCATION == 3);
  CHECK((int) SRegisterFunctions::LOAD_SLOCATION == 4);
}

TEST_CASE("SRegisterFunctions _SLOCATION puts the S register RSELECT addresses on the BUS, and M for RSELECT 0, the LREG of the microcode (manual 8.7)") {
  const unsigned short word = 0123456;
  const unsigned short m    = 0154321;
  SRegisterFunctions   functions(&ONE_K_RAM);
  Registers            registers;
  registers.loadS(0, S5, word);
  registers.loadM(m);
  CHECK(functions.executeBS(Task::EMULATOR, sInstruction(S5, SRegisterFunctions::READ_SLOCATION), &registers) == word);
  CHECK(functions.executeBS(Task::EMULATOR, sInstruction(LREG, SRegisterFunctions::READ_SLOCATION), &registers) == m);
}

TEST_CASE("SRegisterFunctions SLOCATION_ loads the S register RSELECT addresses from M and leaves the BUS undefined, all ones (manual 8.7)") {
  const unsigned short m       = 0154321;
  const unsigned short allOnes = 0177777;
  SRegisterFunctions   functions(&ONE_K_RAM);
  Registers            registers;
  registers.loadM(m);
  CHECK(functions.executeBS(Task::EMULATOR, sInstruction(S5, SRegisterFunctions::LOAD_SLOCATION), &registers) == allOnes);
  CHECK(registers.s(0, S5) == m);
}

TEST_CASE("SRegisterFunctions in the 3K RAM configuration lets a task select its S register bank from BUS[12-14], the bank that its _SLOCATION reads and its SLOCATION_ loads (manual 8.7)") {
  const unsigned short word = 0123456;
  const unsigned short m    = 0154321;
  SRegisterFunctions   functions(&THREE_K_RAM);
  Registers            registers;
  registers.loadS(7, S5, word);
  registers.loadM(m);
  functions.selectBank(Task::EMULATOR, BANK_7);
  CHECK(functions.executeBS(Task::EMULATOR, sInstruction(S5, SRegisterFunctions::READ_SLOCATION), &registers) == word);
  functions.executeBS(Task::EMULATOR, sInstruction(S5, SRegisterFunctions::LOAD_SLOCATION), &registers);
  CHECK(registers.s(7, S5) == m);
  CHECK(registers.s(0, S5) == 0);
}

TEST_CASE("SRegisterFunctions starts every task on S register bank 0, and BUS[12-14] = 0 in the 3K RAM configuration selects it again (manual 8.7)") {
  const unsigned short bank0Word = 0111111;
  const unsigned short bank7Word = 0177777;
  SRegisterFunctions   functions(&THREE_K_RAM);
  Registers            registers;
  registers.loadS(0, S5, bank0Word);
  registers.loadS(7, S5, bank7Word);
  CHECK(functions.executeBS(Task::EMULATOR, sInstruction(S5, SRegisterFunctions::READ_SLOCATION), &registers) == bank0Word);
  functions.selectBank(Task::EMULATOR, BANK_7);
  functions.selectBank(Task::EMULATOR, BANK_0);
  CHECK(functions.executeBS(Task::EMULATOR, sInstruction(S5, SRegisterFunctions::READ_SLOCATION), &registers) == bank0Word);
}

TEST_CASE("SRegisterFunctions resets every task's S register bank to 0, as a reset does, the boot button or the STARTF software boot (manual 8.7, 9.2.2)") {
  const unsigned short bank0Word = 0111111;
  const unsigned short bank7Word = 0177777;
  SRegisterFunctions   functions(&THREE_K_RAM);
  Registers            registers;
  registers.loadS(0, S5, bank0Word);
  registers.loadS(7, S5, bank7Word);
  functions.selectBank(Task::EMULATOR, BANK_7);
  functions.reset();
  CHECK(functions.executeBS(Task::EMULATOR, sInstruction(S5, SRegisterFunctions::READ_SLOCATION), &registers) == bank0Word);
}

TEST_CASE("SRegisterFunctions in the 1K RAM configuration keeps every task on S register bank 0, its only bank, as ContrAlto 2 does (manual 8.0, 8.7)") {
  const unsigned short word = 0123456;
  SRegisterFunctions   functions(&ONE_K_RAM);
  Registers            registers;
  registers.loadS(0, S5, word);
  functions.selectBank(Task::EMULATOR, BANK_7);
  CHECK(functions.executeBS(Task::EMULATOR, sInstruction(S5, SRegisterFunctions::READ_SLOCATION), &registers) == word);
}

TEST_CASE("SRegisterFunctions restored from a snapshot has the S register bank each task selected when it was saved") {
  const unsigned short bank0Word = 0111111;
  const unsigned short bank3Word = 0133333;
  const unsigned short bank7Word = 0177777;
  SRegisterFunctions   saved(&THREE_K_RAM);
  SRegisterFunctions   restored(&THREE_K_RAM);
  Registers            registers;
  registers.loadS(0, S5, bank0Word);
  registers.loadS(3, S5, bank3Word);
  registers.loadS(7, S5, bank7Word);
  saved.selectBank(Task::EMULATOR, BANK_7);
  saved.selectBank(Task::TRIDENT_OUTPUT, BANK_3);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.executeBS(Task::EMULATOR, sInstruction(S5, SRegisterFunctions::READ_SLOCATION), &registers)       == bank7Word);
  CHECK(restored.executeBS(Task::TRIDENT_OUTPUT, sInstruction(S5, SRegisterFunctions::READ_SLOCATION), &registers) == bank3Word);
  CHECK(restored.executeBS(Task::TRIDENT_INPUT, sInstruction(S5, SRegisterFunctions::READ_SLOCATION), &registers)  == bank0Word);
}
