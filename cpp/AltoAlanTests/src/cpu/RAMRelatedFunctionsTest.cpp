#include "doctest.h"

#include "cpu/ControlRAM.hpp"
#include "cpu/MicroInstructionBanks.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/RAMRelatedFunctions.hpp"
#include "cpu/SpecialFunction1.hpp"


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

TEST_CASE("RAMRelatedFunctions RMR<- loads the reset mode register from the BUS (manual 8.4)") {
  const unsigned short  bus = 0177776;
  ControlRAM            rom0(&ONE_K_RAM);
  ControlRAM            ram0(&ONE_K_RAM);
  MicroInstructionBanks banks(&rom0, &ram0, &ONE_K_RAM);
  RAMRelatedFunctions   functions(&ram0, &banks);
  functions.executeF1(RAMRelatedFunctions::RMR, bus);
  CHECK(banks.resetModeRegister() == bus);
}
