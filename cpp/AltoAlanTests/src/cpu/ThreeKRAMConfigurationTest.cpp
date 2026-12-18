#include "doctest.h"

#include "cpu/MicroInstructionBank.hpp"
#include "cpu/ThreeKRAMConfiguration.hpp"


static const int NEXT_1_0_NEXT_2_0 = 01000;
static const int NEXT_1_0_NEXT_2_1 = 00200;
static const int NEXT_1_1_NEXT_2_0 = 00400;
static const int NEXT_1_1_NEXT_2_1 = 00600;

static void checkRow(MicroInstructionBank executing, MicroInstructionBank next10Next20, MicroInstructionBank next10Next21, MicroInstructionBank next11Next20, MicroInstructionBank next11Next21) {
  const ThreeKRAMConfiguration configuration;
  CHECK(configuration.switchMode(executing, NEXT_1_0_NEXT_2_0) == next10Next20);
  CHECK(configuration.switchMode(executing, NEXT_1_0_NEXT_2_1) == next10Next21);
  CHECK(configuration.switchMode(executing, NEXT_1_1_NEXT_2_0) == next11Next20);
  CHECK(configuration.switchMode(executing, NEXT_1_1_NEXT_2_1) == next11Next21);
}

TEST_CASE("ThreeKRAMConfiguration SWMODE goes to the bank that the 3K RAM table gives for the executing bank, NEXT[1] (NEXT bit 400B) and NEXT[2] (NEXT bit 200B) (manual 8.4)") {
  checkRow(MicroInstructionBank::ROM0, MicroInstructionBank::RAM0, MicroInstructionBank::RAM2, MicroInstructionBank::RAM1, MicroInstructionBank::RAM0);
  checkRow(MicroInstructionBank::RAM0, MicroInstructionBank::ROM0, MicroInstructionBank::RAM2, MicroInstructionBank::RAM1, MicroInstructionBank::RAM1);
  checkRow(MicroInstructionBank::RAM1, MicroInstructionBank::ROM0, MicroInstructionBank::RAM2, MicroInstructionBank::RAM0, MicroInstructionBank::RAM0);
  checkRow(MicroInstructionBank::RAM2, MicroInstructionBank::ROM0, MicroInstructionBank::RAM1, MicroInstructionBank::RAM0, MicroInstructionBank::RAM0);
}
