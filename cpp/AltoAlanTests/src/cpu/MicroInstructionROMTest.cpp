#include "doctest.h"

#include "cpu/ALUFunction.hpp"
#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "fakes/PROMImagesFake.hpp"

#include <stdexcept>


static const int          WORDS                       = 1024;
static const int          PROM_COUNT                  = 8;
static const char* const  MICROCODE_PROMS[PROM_COUNT] = {"U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62"};
static const unsigned int NIBBLE                      = 0xFu;
static const unsigned int FROM_ERASED_PROMS           = 0xFFF77BFFu;

static PROMImagesFake erasedMicrocodePROMs() {
  PROMImagesFake proms;
  for (int prom = 0; prom < PROM_COUNT; prom++) {
    proms.erase(MICROCODE_PROMS[prom], WORDS);
  }
  return proms;
}

TEST_CASE("MicroInstructionROM reads PROMs of zeros as all ones but the high-order bits of F1 and F2 and LOAD L: the PROMs hold the complement of the manual 8.3 representation, as ContrAlto loads them") {
  const PROMImagesFake      proms = erasedMicrocodePROMs();
  const MicroInstructionROM rom(&proms);
  for (int address = 0; address < WORDS; address++) {
    const MicroInstruction& instruction = rom.read(address);
    CHECK(instruction.rsel() == 037);
    CHECK(instruction.aluf() == ALUFunction::UNDEFINED_17);
    CHECK(instruction.bs()   == BusSource::READ_DISP);
    CHECK(instruction.f1()   == SpecialFunction1::CONSTANT);
    CHECK(instruction.f2()   == SpecialFunction2::CONSTANT);
    CHECK(instruction.loadT());
    CHECK_FALSE(instruction.loadL());
    CHECK(instruction.next() == 01777);
  }
}

TEST_CASE("MicroInstructionROM takes microinstruction bits 0-3 from U55, then U64, U65, U63, U53, U60, U61, and bits 28-31 from U62, as ContrAlto loads them") {
  const unsigned int allDataLines = NIBBLE;
  const int          nibbleBits   = 4;
  const int          lastAddress  = WORDS - 1;
  for (int prom = 0; prom < PROM_COUNT; prom++) {
    PROMImagesFake proms = erasedMicrocodePROMs();
    for (int address = 0; address < WORDS; address++) {
      proms.store(MICROCODE_PROMS[prom], address, allDataLines);
    }
    const MicroInstructionROM rom(&proms);
    const unsigned int        word = FROM_ERASED_PROMS ^ (allDataLines << (nibbleBits * (PROM_COUNT - 1 - prom)));
    CHECK(rom.word(0) == word);
    CHECK(rom.word(lastAddress) == word);
  }
}

TEST_CASE("MicroInstructionROM drives the PROM address lines with the complement of the ROM address, as ContrAlto loads them") {
  const unsigned int allDataLines = NIBBLE;
  const int          addressBits  = 10;
  const int          allOnes      = WORDS - 1;
  for (int bit = 0; bit < addressBits; bit++) {
    PROMImagesFake proms = erasedMicrocodePROMs();
    for (int prom = 0; prom < PROM_COUNT; prom++) {
      proms.store(MICROCODE_PROMS[prom], allOnes ^ (1 << bit), allDataLines);
    }
    const MicroInstructionROM rom(&proms);
    CHECK(rom.word(1 << bit) == ~FROM_ERASED_PROMS);
    CHECK(rom.word(0) == FROM_ERASED_PROMS);
  }
}

TEST_CASE("MicroInstructionROM decodes the manual 8.3 example L_MD, TASK, :LOCA (LOCA = 325B), 132B and 100325B, from PROMs holding its complement") {
  const unsigned int representation = (0132u << 16) | 0100325u;
  const unsigned int complement     = ~representation;
  const int          address        = 0400;
  const int          nibbleBits     = 4;
  const int          promAddress    = (WORDS - 1) ^ address;
  const int          loca           = 0325;
  PROMImagesFake     proms          = erasedMicrocodePROMs();
  for (int prom = 0; prom < PROM_COUNT; prom++) {
    proms.store(MICROCODE_PROMS[prom], promAddress, (complement >> (nibbleBits * (PROM_COUNT - 1 - prom))) & NIBBLE);
  }
  const MicroInstructionROM rom(&proms);
  const MicroInstruction&   instruction = rom.read(address);
  CHECK(instruction.rsel() == 0);
  CHECK(instruction.aluf() == ALUFunction::BUS);
  CHECK(instruction.bs()   == BusSource::READ_MD);
  CHECK(instruction.f1()   == SpecialFunction1::TASK);
  CHECK(instruction.f2()   == SpecialFunction2::NONE);
  CHECK_FALSE(instruction.loadT());
  CHECK(instruction.loadL());
  CHECK(instruction.next() == loca);
}

TEST_CASE("MicroInstructionROM reads at each address the microinstruction decoded once from the word assembled there") {
  const unsigned int allDataLines = NIBBLE;
  const int          lastAddress  = WORDS - 1;
  const int          promU62      = PROM_COUNT - 1;
  PROMImagesFake     proms        = erasedMicrocodePROMs();
  for (int address = 0; address < WORDS; address++) {
    proms.store(MICROCODE_PROMS[promU62], address, (unsigned int) address & allDataLines);
  }
  const MicroInstructionROM rom(&proms);
  for (int address = 0; address < WORDS; address++) {
    CHECK(rom.read(address).next() == MicroInstruction(rom.word(address)).next());
  }
  CHECK(&rom.read(lastAddress) == &rom.read(lastAddress));
}

TEST_CASE("MicroInstructionROM refuses a microcode PROM that does not hold 1024 nibbles") {
  PROMImagesFake proms = erasedMicrocodePROMs();
  proms.erase("U60", WORDS + 1);
  CHECK_THROWS_AS(MicroInstructionROM rom(&proms), std::logic_error);
}
