#include "doctest.h"

#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/AltoIPROMs.hpp"
#include "cpu/AltoIConstantPROMs.hpp"
#include "cpu/AltoIMicrocodePROMs.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "files/PROMImageFiles.hpp"
#include "hashing/FNV1a.hpp"


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_PROMS          = !AltoIPROMs::present();
static const int  ROM0_WORDS             = 1024;
static const int  CONSTANTS              = 256;
static const int  MICROINSTRUCTION_BYTES = 4;

TEST_CASE("Alto I PROM images: the tests that need them run only when they are in resources/") {
  if (WITHOUT_PROMS) {
    MESSAGE("no Alto I PROM images in " << AltoIPROMs::folder() << ": their tests are skipped (INTERIM_RESOURCES names another resources folder)");
  }
}

TEST_CASE("Alto I ROM0 assembled from the v23 PROM images 00_23.BIN to 37_23.BIN is word for word the one ContrAlto 2 loads (FNV-1a of its 1024 words, by ContrAlto's UCodeMemory.LoadAltoIMicrocode and MapWord, which give the Alto II ROM0 hash of the Alto II test)" * doctest::skip(WITHOUT_PROMS)) {
  const unsigned int        contrAltoHash = 0x8E1EBA09u;
  const PROMImageFiles      proms(AltoIPROMs::folder());
  const AltoIMicrocodePROMs microcodePROMs;
  const MicroInstructionROM rom(&proms, &microcodePROMs);
  FNV1a                     hash;
  for (int address = 0; address < ROM0_WORDS; address++) {
    hash.add(rom.word(address), MICROINSTRUCTION_BYTES);
  }
  CHECK(hash.hash() == contrAltoHash);
}

TEST_CASE("Alto I constant ROM assembled from the v23 PROM images C0_23.BIN to C3_23.BIN is word for word the Alto II's, as AltoConsts23.mu is common to AltoCode23 and AltoIICode3 (the same FNV-1a as the Alto II's from a ContrAlto 2 dump)" * doctest::skip(WITHOUT_PROMS || !AltoIIPROMs::present())) {
  const unsigned int       contrAltoHash = 0x4E461D48u;
  const PROMImageFiles     altoIPROMImages(AltoIPROMs::folder());
  const PROMImageFiles     altoIIPROMImages(AltoIIPROMs::folder());
  const AltoIConstantPROMs constantPROMs;
  const ConstantROM        altoI(&altoIPROMImages, &constantPROMs);
  const ConstantROM        altoII(&altoIIPROMImages);
  FNV1a                    hash;
  for (int address = 0; address < CONSTANTS; address++) {
    CHECK(altoI.read(address) == altoII.read(address));
    hash.addWord16(altoI.read(address));
  }
  CHECK(hash.hash() == contrAltoHash);
}

TEST_SUITE_END();
