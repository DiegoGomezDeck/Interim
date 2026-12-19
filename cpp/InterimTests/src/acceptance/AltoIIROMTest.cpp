#include "doctest.h"

#include "acceptance/AltoIIPROMs.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "files/PROMImageFiles.hpp"
#include "hashing/FNV1a.hpp"


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_PROMS          = !AltoIIPROMs::present();
static const int  ROM0_WORDS             = 1024;
static const int  CONSTANTS              = 256;
static const int  MICROINSTRUCTION_BYTES = 4;

TEST_CASE("Alto II PROM images: the tests that need them run only when they are in resources/") {
  if (WITHOUT_PROMS) {
    MESSAGE("no Alto II PROM images in " << AltoIIPROMs::folder() << ": their tests are skipped (INTERIM_RESOURCES names another resources folder)");
  }
}

TEST_CASE("Alto II ROM0 assembled from the PROM images U55 to U62 is word for word the one ContrAlto 2 loads (FNV-1a of its 1024 words, from a ContrAlto dump)" * doctest::skip(WITHOUT_PROMS)) {
  const unsigned int        contrAltoHash = 0x2F909A58u;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  FNV1a                     hash;
  for (int address = 0; address < ROM0_WORDS; address++) {
    hash.add(rom.word(address), MICROINSTRUCTION_BYTES);
  }
  CHECK(hash.hash() == contrAltoHash);
}

TEST_CASE("Alto II constant ROM assembled from the PROM images C0 to C3 is word for word the one ContrAlto 2 loads (FNV-1a of its 256 words, from a ContrAlto dump)" * doctest::skip(WITHOUT_PROMS)) {
  const unsigned int   contrAltoHash = 0x4E461D48u;
  const PROMImageFiles proms(AltoIIPROMs::folder());
  const ConstantROM    rom(&proms);
  FNV1a                hash;
  for (int address = 0; address < CONSTANTS; address++) {
    hash.addWord16(rom.read(address));
  }
  CHECK(hash.hash() == contrAltoHash);
}

TEST_SUITE_END();
