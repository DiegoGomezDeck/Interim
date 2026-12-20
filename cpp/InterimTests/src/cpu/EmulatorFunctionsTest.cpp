#include "doctest.h"

#include "cpu/BusSource.hpp"
#include "cpu/EmulatorFunctions.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/NoDispatchPROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SRegisterFunctions.hpp"
#include "cpu/ThreeKRAMConfiguration.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotCopy.hpp"


static const OneKRAMConfiguration   ONE_K_RAM;
static const ThreeKRAMConfiguration THREE_K_RAM;
static const NoDispatchPROM         NO_DISPATCH_PROM;
static const int                    RSEL_OFFSET = 27;
static const int                    BS_OFFSET   = 20;
static const int                    F1_OFFSET   = 16;
static const int                    S5          = 5;
static const unsigned short         BANK_7      = 016;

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

TEST_CASE("EmulatorFunctions ESRB<- selects the emulator's S register bank from the BUS on the RAM board's S registers, BUS[12-14] in the 3K RAM configuration (manual 8.7)") {
  const unsigned short word = 0123456;
  SRegisterFunctions   sRegisters(&THREE_K_RAM);
  EmulatorFunctions    functions(&sRegisters, &NO_DISPATCH_PROM);
  Registers            registers;
  registers.loadS(7, S5, word);
  functions.executeF1(EmulatorFunctions::ESRB, BANK_7);
  CHECK(sRegisters.executeBS(Task::EMULATOR, sInstruction(EmulatorFunctions::READ_SLOCATION), &registers) == word);
}

TEST_CASE("EmulatorFunctions emulates ESRB<-") {
  SRegisterFunctions      sRegisters(&ONE_K_RAM);
  const EmulatorFunctions functions(&sRegisters, &NO_DISPATCH_PROM);
  CHECK(functions.isEmulated(MicroInstruction((unsigned int) EmulatorFunctions::ESRB << F1_OFFSET)));
}

TEST_CASE("EmulatorFunctions restored from a snapshot has the STARTF software boot request it was saved with") {
  const unsigned short softwareBoot = 0100000;
  SRegisterFunctions   sRegisters(&ONE_K_RAM);
  EmulatorFunctions    saved(&sRegisters, &NO_DISPATCH_PROM);
  EmulatorFunctions    restored(&sRegisters, &NO_DISPATCH_PROM);
  saved.executeF1(EmulatorFunctions::STARTF, softwareBoot);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.isSoftwareBootRequested());
}
