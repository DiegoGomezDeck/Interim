#include "doctest.h"

#include "cpu/ConstantROM.hpp"
#include "cpu/DispatchPROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/OldDispatchPROMChip.hpp"
#include "microassembler/AssembledPROMs.hpp"

#include <vector>


static const int MICROINSTRUCTIONS = 1024;
static const int CONSTANTS         = 256;

static AssembledMicrocode scrambledMicrocode() {
  const unsigned int          stride = 2654435761u;
  std::vector<unsigned int>   words;
  std::vector<unsigned short> constants;
  for (unsigned int address = 0; address < MICROINSTRUCTIONS; address++) {
    words.push_back(address * stride);
  }
  for (unsigned int address = 0; address < CONSTANTS; address++) {
    constants.push_back((unsigned short) (address * stride >> 16));
  }
  return AssembledMicrocode(words, constants, MICROINSTRUCTIONS, CONSTANTS, CONSTANTS);
}

TEST_CASE("AssembledPROMs are the images from which an Alto II reads back every microinstruction") {
  const AssembledMicrocode  microcode = scrambledMicrocode();
  const AssembledPROMs      proms(microcode);
  const MicroInstructionROM rom(&proms);
  for (int address = 0; address < MICROINSTRUCTIONS; address++) {
    CHECK(rom.word(address) == microcode.word(address));
  }
}

TEST_CASE("AssembledPROMs are the images from which an Alto II reads back every constant") {
  const AssembledMicrocode microcode = scrambledMicrocode();
  const AssembledPROMs     proms(microcode);
  const ConstantROM        rom(&proms);
  for (int address = 0; address < CONSTANTS; address++) {
    CHECK(rom.read(address) == microcode.constant(address));
  }
}

TEST_CASE("AssembledPROMs have a dispatch PROM that is empty, as no microinstruction of the assembler uses it") {
  const AssembledPROMs      proms(scrambledMicrocode());
  const OldDispatchPROMChip chip;
  CHECK(proms.size(chip.prom()) == 256);
  const DispatchPROM dispatch(&proms, &chip);
  CHECK(proms.read(chip.prom(), 5) == 0u);
}

TEST_CASE("AssembledPROMs name each of the PROMs of an Alto II") {
  const AssembledPROMs proms(scrambledMicrocode());
  CHECK(proms.names() == std::vector<std::string>({"ACSOURCE.OLD", "C0", "C1", "C2", "C3", "U53", "U55", "U60", "U61", "U62", "U63", "U64", "U65"}));
}
