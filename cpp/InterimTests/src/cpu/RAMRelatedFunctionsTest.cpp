#include "doctest.h"

#include "cpu/ControlRAM.hpp"
#include "cpu/MicroInstructionBanks.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/RAMRelatedFunctions.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshot/SnapshotEntries.hpp"


static const OneKRAMConfiguration ONE_K_RAM;

TEST_CASE("RAMRelatedFunctions names the RAM-related F1s SWMODE, WRTRAM, RDRAM and RMR<- with their codes of appendix A; without the 3K RAM option F1 13B is RMR<- in every RAM-related task (manual 8.7)") {
  CHECK((int) RAMRelatedFunctions::SWMODE == 010);
  CHECK((int) RAMRelatedFunctions::WRTRAM == 011);
  CHECK((int) RAMRelatedFunctions::RDRAM  == 012);
  CHECK((int) RAMRelatedFunctions::RMR    == 013);
}

TEST_CASE("RAMRelatedFunctions tells the RAM-related F1s from the other F1s") {
  const int functions = 020;
  for (int f1 = 0; f1 < functions; f1++) {
    const bool ramRelated = f1 == 010 || f1 == 011 || f1 == 012 || f1 == 013;
    CHECK(RAMRelatedFunctions::isRAMRelated((SpecialFunction1) f1) == ramRelated);
  }
}

TEST_CASE("RAMRelatedFunctions RMR<- loads the reset mode register from the ALU output (Alto I CRAM p.33, p.36; 216643A sheet 6 IBUS, sheet 13 U66, U78)") {
  const unsigned short  aluOutput = 0177776;
  ControlRAM            rom0(&ONE_K_RAM);
  ControlRAM            ram0(&ONE_K_RAM);
  MicroInstructionBanks banks(&rom0, &ram0, &ONE_K_RAM);
  RAMRelatedFunctions   functions(&ram0, &banks);
  functions.executeF1(RAMRelatedFunctions::RMR, aluOutput);
  CHECK(banks.resetModeRegister() == aluOutput);
}

TEST_CASE("RAMRelatedFunctions restored from a snapshot completes the SWMODE it was saved with") {
  const int             anyNext = 0;
  ControlRAM            rom0(&ONE_K_RAM);
  ControlRAM            ram0(&ONE_K_RAM);
  MicroInstructionBanks banks(&rom0, &ram0, &ONE_K_RAM);
  RAMRelatedFunctions   saved(&ram0, &banks);
  RAMRelatedFunctions   restored(&ram0, &banks);
  saved.executeF1(RAMRelatedFunctions::SWMODE, 0);
  SnapshotCopy::copy(saved, &restored);
  CHECK(!restored.stopsNextCycle());
  restored.completeSWMODE(Task::EMULATOR, anyNext);
  CHECK(banks.bank(Task::EMULATOR) == MicroInstructionBank::RAM0);
}

TEST_CASE("RAMRelatedFunctions restored from a snapshot completes the WRTRAM it was saved with and then takes the system clock stop, as NxtClkInh stretches the microinstruction after it (217812E CRAM3K sh.8)") {
  const unsigned short  high = 0132;
  const unsigned short  low  = 0100325;
  ControlRAM            rom0(&ONE_K_RAM);
  ControlRAM            ram0(&ONE_K_RAM);
  MicroInstructionBanks banks(&rom0, &ram0, &ONE_K_RAM);
  RAMRelatedFunctions   saved(&ram0, &banks);
  RAMRelatedFunctions   restored(&ram0, &banks);
  saved.executeF1(RAMRelatedFunctions::WRTRAM, 0);
  SnapshotCopy::copy(saved, &restored);
  CHECK(!restored.stopsNextCycle());
  restored.completeWRTRAM(high, low);
  CHECK(ram0.read(0).next() == 0325);
  CHECK(restored.stopsNextCycle());
}

TEST_CASE("RAMRelatedFunctions restored from a snapshot taken after it spent its system clock stop in a memory wait completes the WRTRAM it was saved with and takes no other stop (217812E CRAM3K sh.8)") {
  const unsigned short  high = 0132;
  const unsigned short  low  = 0100325;
  ControlRAM            rom0(&ONE_K_RAM);
  ControlRAM            ram0(&ONE_K_RAM);
  MicroInstructionBanks banks(&rom0, &ram0, &ONE_K_RAM);
  RAMRelatedFunctions   saved(&ram0, &banks);
  RAMRelatedFunctions   restored(&ram0, &banks);
  saved.executeF1(RAMRelatedFunctions::WRTRAM, 0);
  REQUIRE(saved.spendsSystemClockStopInMemoryWait());
  SnapshotCopy::copy(saved, &restored);
  restored.completeWRTRAM(high, low);
  CHECK(ram0.read(0).next() == 0325);
  CHECK(!restored.stopsNextCycle());
}

TEST_CASE("RAMRelatedFunctions restored from a snapshot completes the RDRAM it was saved with and then takes the system clock stop (217812E CRAM3K sh.8)") {
  const unsigned short  bus = 0177777;
  const int             mpc = 0;
  ControlRAM            rom0(&ONE_K_RAM);
  ControlRAM            ram0(&ONE_K_RAM);
  MicroInstructionBanks banks(&rom0, &ram0, &ONE_K_RAM);
  RAMRelatedFunctions   saved(&ram0, &banks);
  RAMRelatedFunctions   restored(&ram0, &banks);
  saved.executeF1(RAMRelatedFunctions::RDRAM, 0);
  SnapshotCopy::copy(saved, &restored);
  CHECK(!restored.stopsNextCycle());
  CHECK(restored.completeRDRAM(bus, mpc) != bus);
  CHECK(restored.stopsNextCycle());
}

TEST_CASE("RAMRelatedFunctions saves its system clock stop as one state: 0 none, 1 pending for the next cycle, 2 spent in a memory wait") {
  ControlRAM            rom0(&ONE_K_RAM);
  ControlRAM            ram0(&ONE_K_RAM);
  MicroInstructionBanks banks(&rom0, &ram0, &ONE_K_RAM);
  RAMRelatedFunctions   functions(&ram0, &banks);
  functions.executeF1(RAMRelatedFunctions::WRTRAM, 0);
  CHECK(SnapshotEntries::savedBy(functions).at("systemClockStop").number() == 0);
  REQUIRE(functions.spendsSystemClockStopInMemoryWait());
  CHECK(SnapshotEntries::savedBy(functions).at("systemClockStop").number() == 2);
  functions.completeWRTRAM(0, 0);
  CHECK(SnapshotEntries::savedBy(functions).at("systemClockStop").number() == 0);
  functions.executeF1(RAMRelatedFunctions::WRTRAM, 0);
  functions.completeWRTRAM(0, 0);
  CHECK(SnapshotEntries::savedBy(functions).at("systemClockStop").number() == 1);
}
