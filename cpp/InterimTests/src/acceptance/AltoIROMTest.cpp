#include "doctest.h"

#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/AltoIPROMs.hpp"
#include "cpu/AltoIConstantPROMs.hpp"
#include "cpu/AltoIMicrocodePROMs.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "files/PROMImageFiles.hpp"
#include "hashing/FNV1a.hpp"

#include <algorithm>
#include <cstddef>
#include <set>
#include <utility>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PROMS      = !AltoIPROMs::present();
static const int         ROM0_WORDS         = 1024;
static const int         CONSTANTS          = 256;
static const int         INSTRUCTION_BYTES  = 3;
static const int         NEXT_BITS          = 10;
static const int         NEXT               = ROM0_WORDS - 1;
static const int         FIRST_TAIL_WORD    = 01724;
static const std::size_t ALTO_CODE_24_WORDS = 971;

static bool inAltoCode24(int address) {
  const std::set<int> changed = {05, 06, 0114, 01031, 01345, 01364, 01434, 01435, 01440};
  return address < FIRST_TAIL_WORD && changed.count(address) == 0;
}

static unsigned int instruction(unsigned int word) {
  return word >> NEXT_BITS;
}

TEST_CASE("Alto I PROM images: the tests that need them run only when they are in resources/") {
  if (WITHOUT_PROMS) {
    MESSAGE("no Alto I PROM images in " << AltoIPROMs::folder() << ": their tests are skipped (INTERIM_RESOURCES names another resources folder)");
  }
}

TEST_CASE("Alto I ROM0 assembled from the v23 PROM images 00_23.BIN to 37_23.BIN holds, outside the 53 words where it is not AltoCode24, the microinstructions MU assembles from AltoCode24.mu (CHM Indigo/AltoSource/ALTOCODE24.MU!2, derived from the lost AltoCode23.mu) with their successors: FNV-1a of the 971 sorted pairs of instruction and successor instruction, NEXT left out" * doctest::skip(WITHOUT_PROMS)) {
  const unsigned int        altoCode24Hash = 0xF920A4A5u;
  const PROMImageFiles      proms(AltoIPROMs::folder());
  const AltoIMicrocodePROMs microcodePROMs;
  const MicroInstructionROM rom(&proms, &microcodePROMs);
  std::vector<std::pair<unsigned int, unsigned int>> pairs;
  for (int address = 0; address < ROM0_WORDS; address++) {
    if (inAltoCode24(address)) {
      const unsigned int word = rom.word(address);
      pairs.push_back({instruction(word), instruction(rom.word(word & NEXT))});
    }
  }
  std::sort(pairs.begin(), pairs.end());
  FNV1a hash;
  for (const std::pair<unsigned int, unsigned int>& pair : pairs) {
    hash.add(pair.first, INSTRUCTION_BYTES);
    hash.add(pair.second, INSTRUCTION_BYTES);
  }
  CHECK(pairs.size() == ALTO_CODE_24_WORDS);
  CHECK(hash.hash() == altoCode24Hash);
}

TEST_CASE("Alto I constant ROM assembled from the v23 PROM images C0_23.BIN to C3_23.BIN is word for word the Alto II's, as AltoConsts23.mu is common to AltoCode23 and AltoIICode3" * doctest::skip(WITHOUT_PROMS || !AltoIIPROMs::present())) {
  const PROMImageFiles     altoIPROMImages(AltoIPROMs::folder());
  const PROMImageFiles     altoIIPROMImages(AltoIIPROMs::folder());
  const AltoIConstantPROMs constantPROMs;
  const ConstantROM        altoI(&altoIPROMImages, &constantPROMs);
  const ConstantROM        altoII(&altoIIPROMImages);
  for (int address = 0; address < CONSTANTS; address++) {
    CHECK(altoI.read(address) == altoII.read(address));
  }
}

TEST_SUITE_END();
