#include "doctest.h"

#include "cpu/AltoIConstantPROMs.hpp"
#include "cpu/ConstantROM.hpp"
#include "fakes/PROMImagesFake.hpp"


static const int         CONSTANTS                  = 256;
static const int         PROM_COUNT                 = 4;
static const char* const CONSTANT_PROMS[PROM_COUNT] = {"C0_23.BIN", "C1_23.BIN", "C2_23.BIN", "C3_23.BIN"};

static PROMImagesFake erasedAltoIConstantPROMs() {
  PROMImagesFake proms;
  for (int prom = 0; prom < PROM_COUNT; prom++) {
    proms.erase(CONSTANT_PROMS[prom], CONSTANTS);
  }
  return proms;
}

TEST_CASE("AltoIConstantPROMs names the Alto I's constant PROMs of the v23 dump, C0_23.BIN for BUS[0-3] to C3_23.BIN for BUS[12-15], as ContrAlto 2 loads them") {
  const AltoIConstantPROMs constantPROMs;
  for (int prom = 0; prom < PROM_COUNT; prom++) {
    CHECK(constantPROMs.prom(prom) == CONSTANT_PROMS[prom]);
  }
}

TEST_CASE("ConstantROM reads the Alto I's constant PROMs of zeros as constants of zeros: unlike the Alto II's, they hold the constants themselves, as ContrAlto 2 loads them (ConstantMemory.LoadConstants with flip)") {
  const unsigned short     zero  = 0;
  const PROMImagesFake     proms = erasedAltoIConstantPROMs();
  const AltoIConstantPROMs constantPROMs;
  const ConstantROM        rom(&proms, &constantPROMs);
  for (int address = 0; address < CONSTANTS; address++) {
    CHECK(rom.read(address) == zero);
  }
}

TEST_CASE("ConstantROM takes the Alto I's BUS[0-3] from C0_23.BIN down to BUS[12-15] from C3_23.BIN, each PROM's data lines in reverse order, as ContrAlto 2 loads them") {
  const unsigned int dataLine0     = 1u;
  const int          nibbleBits    = 4;
  const unsigned int reversedLine0 = 010u;
  for (int prom = 0; prom < PROM_COUNT; prom++) {
    PROMImagesFake proms = erasedAltoIConstantPROMs();
    for (int address = 0; address < CONSTANTS; address++) {
      proms.store(CONSTANT_PROMS[prom], address, dataLine0);
    }
    const AltoIConstantPROMs constantPROMs;
    const ConstantROM        rom(&proms, &constantPROMs);
    const unsigned int       constant = reversedLine0 << (nibbleBits * (PROM_COUNT - 1 - prom));
    CHECK(rom.read(0) == constant);
    CHECK(rom.read(CONSTANTS - 1) == constant);
  }
}
