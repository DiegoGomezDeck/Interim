#include "doctest.h"

#include "cpu/ConstantROM.hpp"
#include "fakes/PROMImagesFake.hpp"

#include <stdexcept>


static const int         CONSTANTS                  = 256;
static const int         PROM_COUNT                 = 4;
static const char* const CONSTANT_PROMS[PROM_COUNT] = {"C0", "C1", "C2", "C3"};

static PROMImagesFake erasedConstantPROMs() {
  PROMImagesFake proms;
  for (int prom = 0; prom < PROM_COUNT; prom++) {
    proms.erase(CONSTANT_PROMS[prom], CONSTANTS);
  }
  return proms;
}

TEST_CASE("ConstantROM reads PROMs of zeros as constants of all ones: the PROMs hold the complement, as ContrAlto loads them") {
  const unsigned short allOnes = 0177777;
  const PROMImagesFake proms   = erasedConstantPROMs();
  const ConstantROM    rom(&proms);
  for (int address = 0; address < CONSTANTS; address++) {
    CHECK(rom.read(address) == allOnes);
  }
}

TEST_CASE("ConstantROM takes BUS[0-3] from C0 down to BUS[12-15] from C3, each PROM's data lines in reverse order, as ContrAlto loads them") {
  const unsigned int dataLine0     = 1u;
  const int          nibbleBits    = 4;
  const int          lastAddress   = CONSTANTS - 1;
  const unsigned int reversedLine0 = 010u;
  for (int prom = 0; prom < PROM_COUNT; prom++) {
    PROMImagesFake proms = erasedConstantPROMs();
    for (int address = 0; address < CONSTANTS; address++) {
      proms.store(CONSTANT_PROMS[prom], address, dataLine0);
    }
    const ConstantROM    rom(&proms);
    const unsigned short constant = (unsigned short) ~(reversedLine0 << (nibbleBits * (PROM_COUNT - 1 - prom)));
    CHECK(rom.read(0) == constant);
    CHECK(rom.read(lastAddress) == constant);
  }
}

TEST_CASE("ConstantROM drives each PROM address line from a scrambled bit of RSELECT.BS, as ContrAlto loads them") {
  const int            addressBits                = 8;
  const int            promLineOfBit[addressBits] = {7, 2, 1, 0, 3, 4, 5, 6};
  const unsigned int   allDataLines               = 0xFu;
  const unsigned short zero                       = 0;
  const unsigned short allOnes                    = 0177777;
  for (int bit = 0; bit < addressBits; bit++) {
    PROMImagesFake proms = erasedConstantPROMs();
    for (int prom = 0; prom < PROM_COUNT; prom++) {
      proms.store(CONSTANT_PROMS[prom], 1 << promLineOfBit[bit], allDataLines);
    }
    const ConstantROM rom(&proms);
    CHECK(rom.read(1 << bit) == zero);
    CHECK(rom.read(0) == allOnes);
  }
}

TEST_CASE("ConstantROM refuses a constant PROM that does not hold 256 nibbles") {
  PROMImagesFake proms = erasedConstantPROMs();
  proms.erase("C2", CONSTANTS + 1);
  CHECK_THROWS_AS(ConstantROM rom(&proms), std::logic_error);
}
