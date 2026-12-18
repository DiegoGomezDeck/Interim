#include "doctest.h"

#include "cpu/AltoIMicrocodePROMs.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "fakes/PROMImagesFake.hpp"

#include <stdexcept>
#include <string>


static const int          WORDS             = 1024;
static const int          PAGES             = 4;
static const int          PAGE_WORDS        = 0400;
static const int          NIBBLES_PER_WORD  = 8;
static const int          NIBBLE_BITS       = 4;
static const unsigned int ALL_DATA_LINES    = 0xFu;
static const unsigned int FROM_ERASED_PROMS = 0xFFF77BFFu;

static std::string altoIPROM(int page, int nibble) {
  return std::to_string(page) + std::to_string(nibble) + "_23.BIN";
}

static PROMImagesFake erasedAltoIPROMs() {
  PROMImagesFake proms;
  for (int page = 0; page < PAGES; page++) {
    for (int nibble = 0; nibble < NIBBLES_PER_WORD; nibble++) {
      proms.erase(altoIPROM(page, nibble), PAGE_WORDS);
    }
  }
  return proms;
}

TEST_CASE("AltoIMicrocodePROMs names the Alto I's 32 microcode PROMs of 256 nibbles, 00_23.BIN to 37_23.BIN, the v23 dump ContrAlto 2 loads: the first digit is the page, the second the nibble") {
  const AltoIMicrocodePROMs microcodePROMs;
  CHECK(microcodePROMs.proms() == PAGES * NIBBLES_PER_WORD);
  CHECK(microcodePROMs.nibbles() == PAGE_WORDS);
  CHECK(microcodePROMs.prom(0) == "00_23.BIN");
  CHECK(microcodePROMs.prom(11) == "13_23.BIN");
  CHECK(microcodePROMs.prom(31) == "37_23.BIN");
}

TEST_CASE("MicroInstructionROM assembles the Alto I's ROM0 from AltoIMicrocodePROMs: PROM PN_23.BIN gives page P, 400B words from P*400B, bits 4N to 4N+3, as ContrAlto 2 loads them") {
  for (int page = 0; page < PAGES; page++) {
    for (int nibble = 0; nibble < NIBBLES_PER_WORD; nibble++) {
      PROMImagesFake proms = erasedAltoIPROMs();
      for (int address = 0; address < PAGE_WORDS; address++) {
        proms.store(altoIPROM(page, nibble), address, ALL_DATA_LINES);
      }
      const AltoIMicrocodePROMs microcodePROMs;
      const MicroInstructionROM rom(&proms, &microcodePROMs);
      const unsigned int        word = FROM_ERASED_PROMS ^ (ALL_DATA_LINES << (NIBBLE_BITS * (NIBBLES_PER_WORD - 1 - nibble)));
      for (int address = 0; address < WORDS; address++) {
        const bool onPage = address / PAGE_WORDS == page;
        CHECK(rom.word(address) == (onPage ? word : FROM_ERASED_PROMS));
      }
    }
  }
}

TEST_CASE("MicroInstructionROM drives the Alto I's microcode PROM address lines with the complement of the 8 low-order bits of the ROM address, as ContrAlto 2 loads them") {
  const int addressBits = 8;
  const int allOnes     = PAGE_WORDS - 1;
  const int page        = 2;
  for (int bit = 0; bit < addressBits; bit++) {
    PROMImagesFake proms = erasedAltoIPROMs();
    for (int nibble = 0; nibble < NIBBLES_PER_WORD; nibble++) {
      proms.store(altoIPROM(page, nibble), allOnes ^ (1 << bit), ALL_DATA_LINES);
    }
    const AltoIMicrocodePROMs microcodePROMs;
    const MicroInstructionROM rom(&proms, &microcodePROMs);
    CHECK(rom.word(page * PAGE_WORDS + (1 << bit)) == ~FROM_ERASED_PROMS);
    CHECK(rom.word(page * PAGE_WORDS) == FROM_ERASED_PROMS);
  }
}

TEST_CASE("MicroInstructionROM refuses an Alto I microcode PROM that does not hold 256 nibbles") {
  PROMImagesFake proms = erasedAltoIPROMs();
  proms.erase("25_23.BIN", PAGE_WORDS * 4);
  const AltoIMicrocodePROMs microcodePROMs;
  CHECK_THROWS_WITH_AS(MicroInstructionROM(&proms, &microcodePROMs), "a microcode PROM holds 256 nibbles", std::logic_error);
}
