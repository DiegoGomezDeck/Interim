#include "doctest.h"

#include "acceptance/AltoIIHashes.hpp"
#include "cpu/ControlRAM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "hashing/FNV1a.hpp"


TEST_SUITE_BEGIN("acceptance");

static const int                  CONTROL_RAM_WORDS       = 1024;
static const int                  WORD_BYTES              = 4;
static const unsigned int         CONTRALTO_EMPTY_RAM     = 0x76EFDDC5u;
static const unsigned short       RAM_ADDRESS_3           = 3;
static const unsigned short       HIGH_HALF               = 0123456;
static const unsigned short       LOW_HALF                = 054321;
static const unsigned int         CONTRALTO_INVERTED_BITS = 0x00088400u;
static const OneKRAMConfiguration ONE_K_RAM;

TEST_CASE("AltoIIHashes hashes a control RAM no WRTRAM has written as ContrAlto 2's oracle hashes its own, every word 0") {
  const ControlRAM ram(&ONE_K_RAM);
  CHECK(AltoIIHashes::controlRAM(ram) == CONTRALTO_EMPTY_RAM);
}

TEST_CASE("AltoIIHashes hashes the control RAM as ContrAlto 2's oracle hashes UCodeMemory.UCodeRAM: each of the 1024 words, high byte first, as WRTRAM stored it with the high-order bits of F1 and F2 and LOAD L inverted (manual 8.3)") {
  ControlRAM ram(&ONE_K_RAM);
  ram.loadAddress(RAM_ADDRESS_3);
  ram.write(HIGH_HALF, LOW_HALF);
  const unsigned int written = ((((unsigned int) HIGH_HALF) << 16) | LOW_HALF) ^ CONTRALTO_INVERTED_BITS;
  FNV1a              expected;
  for (int address = 0; address < CONTROL_RAM_WORDS; address++) {
    expected.add(address == RAM_ADDRESS_3 ? written : 0, WORD_BYTES);
  }
  CHECK(AltoIIHashes::controlRAM(ram) == expected.hash());
}

TEST_SUITE_END();
