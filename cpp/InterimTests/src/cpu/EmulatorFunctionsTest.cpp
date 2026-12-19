#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/EmulatorFunctions.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/NoDispatchPROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/Registers.hpp"
#include "cpu/ThreeKRAMConfiguration.hpp"


static const OneKRAMConfiguration   ONE_K_RAM;
static const ThreeKRAMConfiguration THREE_K_RAM;
static const NoDispatchPROM         NO_DISPATCH_PROM;
static const int                    RSEL_OFFSET = 27;
static const int                    BS_OFFSET   = 20;
static const int                    F1_OFFSET   = 16;
static const int                    S5          = 5;
static const unsigned short         BANK_7      = 016;
static const unsigned short         BANK_0      = 0177761;

static MicroInstruction sInstruction(BusSource bs) {
  return MicroInstruction((unsigned int) S5 << RSEL_OFFSET | (unsigned int) bs << BS_OFFSET);
}


TEST_CASE("EmulatorFunctions names the emulator's task-specific F2s with their codes of manual 3.4 and appendix A") {
  CHECK((int) EmulatorFunctions::BUSODD   == 010);
  CHECK((int) EmulatorFunctions::MAGIC    == 011);
  CHECK((int) EmulatorFunctions::LOAD_DNS == 012);
  CHECK((int) EmulatorFunctions::ACDEST   == 013);
  CHECK((int) EmulatorFunctions::LOAD_IR  == 014);
  CHECK((int) EmulatorFunctions::IDISP    == 015);
  CHECK((int) EmulatorFunctions::ACSOURCE == 016);
}

TEST_CASE("EmulatorFunctions names the emulator's task-specific bus sources, the S registers of the RAM board, with their codes of manual 8.4 and appendix A") {
  CHECK((int) EmulatorFunctions::READ_SLOCATION == 3);
  CHECK((int) EmulatorFunctions::LOAD_SLOCATION == 4);
}

TEST_CASE("EmulatorFunctions names the emulator's F1s of the SIO instruction with their codes of manual 3.4 and appendix A") {
  CHECK((int) EmulatorFunctions::RSNF   == 016);
  CHECK((int) EmulatorFunctions::STARTF == 017);
}

TEST_CASE("EmulatorFunctions names ESRB<-, the emulator F1 that sets its S register bank, with its code of manual 8.7 and appendix A") {
  CHECK((int) EmulatorFunctions::ESRB == 015);
}

TEST_CASE("EmulatorFunctions ESRB<- in the 3K RAM configuration sets the emulator's S register bank from BUS[12-14], the bank that _SLOCATION reads and SLOCATION_ loads (manual 8.7)") {
  const unsigned short word = 0123456;
  const unsigned short m    = 0154321;
  EmulatorFunctions    functions(&THREE_K_RAM, &NO_DISPATCH_PROM);
  Registers            registers;
  registers.loadS(7, S5, word);
  registers.loadM(m);
  functions.executeF1(EmulatorFunctions::ESRB, BANK_7);
  CHECK(functions.executeBS(sInstruction(EmulatorFunctions::READ_SLOCATION), &registers) == word);
  functions.executeBS(sInstruction(EmulatorFunctions::LOAD_SLOCATION), &registers);
  CHECK(registers.s(7, S5) == m);
  CHECK(registers.s(0, S5) == 0);
}

TEST_CASE("EmulatorFunctions starts on S register bank 0, and ESRB<- in the 3K RAM configuration goes back to it with BUS[12-14] = 0 (manual 8.7)") {
  const unsigned short bank0Word = 0111111;
  const unsigned short bank7Word = 0177777;
  EmulatorFunctions    functions(&THREE_K_RAM, &NO_DISPATCH_PROM);
  Registers            registers;
  registers.loadS(0, S5, bank0Word);
  registers.loadS(7, S5, bank7Word);
  CHECK(functions.executeBS(sInstruction(EmulatorFunctions::READ_SLOCATION), &registers) == bank0Word);
  functions.executeF1(EmulatorFunctions::ESRB, BANK_7);
  functions.executeF1(EmulatorFunctions::ESRB, BANK_0);
  CHECK(functions.executeBS(sInstruction(EmulatorFunctions::READ_SLOCATION), &registers) == bank0Word);
}

TEST_CASE("EmulatorFunctions resets its S register bank to 0, as a reset does, the boot button or the STARTF software boot (manual 8.7, 9.2.2)") {
  const unsigned short bank0Word = 0111111;
  const unsigned short bank7Word = 0177777;
  EmulatorFunctions    functions(&THREE_K_RAM, &NO_DISPATCH_PROM);
  Registers            registers;
  registers.loadS(0, S5, bank0Word);
  registers.loadS(7, S5, bank7Word);
  functions.executeF1(EmulatorFunctions::ESRB, BANK_7);
  functions.resetSRegisterBank();
  CHECK(functions.executeBS(sInstruction(EmulatorFunctions::READ_SLOCATION), &registers) == bank0Word);
}

TEST_CASE("EmulatorFunctions ESRB<- in the 1K RAM configuration keeps the emulator on S register bank 0, its only bank, as ContrAlto 2 does (manual 8.0, 8.7)") {
  const unsigned short word = 0123456;
  EmulatorFunctions    functions(&ONE_K_RAM, &NO_DISPATCH_PROM);
  Registers            registers;
  registers.loadS(0, S5, word);
  functions.executeF1(EmulatorFunctions::ESRB, BANK_7);
  CHECK(functions.executeBS(sInstruction(EmulatorFunctions::READ_SLOCATION), &registers) == word);
}

TEST_CASE("EmulatorFunctions emulates ESRB<-") {
  const EmulatorFunctions functions(&ONE_K_RAM, &NO_DISPATCH_PROM);
  CHECK(functions.isEmulated(MicroInstruction((unsigned int) EmulatorFunctions::ESRB << F1_OFFSET)));
}
