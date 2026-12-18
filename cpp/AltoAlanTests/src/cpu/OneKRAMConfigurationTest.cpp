#include "doctest.h"

#include "cpu/MicroInstructionBank.hpp"
#include "cpu/OneKRAMConfiguration.hpp"


TEST_CASE("OneKRAMConfiguration SWMODE goes from ROM0 to RAM0 and from RAM0 to ROM0, whatever NEXT is, the manual's first table (manual 8.4)") {
  const OneKRAMConfiguration configuration;
  const int                  next = 01777;
  CHECK(configuration.switchMode(MicroInstructionBank::ROM0, 0)    == MicroInstructionBank::RAM0);
  CHECK(configuration.switchMode(MicroInstructionBank::ROM0, next) == MicroInstructionBank::RAM0);
  CHECK(configuration.switchMode(MicroInstructionBank::RAM0, 0)    == MicroInstructionBank::ROM0);
  CHECK(configuration.switchMode(MicroInstructionBank::RAM0, next) == MicroInstructionBank::ROM0);
}
