#include "doctest.h"

#include "acceptance/WrittenMicrocode.hpp"
#include "cpu/ControlRAM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"

#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const int                  CONTROL_RAM_WORDS = 1024;
static const unsigned short       RAM_ADDRESS_3     = 3;
static const unsigned short       HIGH_HALF         = 0123456;
static const unsigned short       LOW_HALF          = 054321;
static const OneKRAMConfiguration ONE_K_RAM;

TEST_CASE("WrittenMicrocode counts no word written in a control RAM no WRTRAM has written") {
  const ControlRAM ram(&ONE_K_RAM);
  CHECK(WrittenMicrocode::writtenWords(ram) == 0);
}

TEST_CASE("WrittenMicrocode gives each control RAM word as the high and low halfwords WRTRAM was given, undoing the inversion of the high-order bits of F1 and F2 and LOAD L that WRTRAM stores (manual 8.3), and counts the words written") {
  ControlRAM ram(&ONE_K_RAM);
  ram.loadAddress(RAM_ADDRESS_3);
  ram.write(HIGH_HALF, LOW_HALF);
  const std::vector<unsigned short> halfwords = WrittenMicrocode::halfwords(ram);
  REQUIRE(halfwords.size() == 2 * CONTROL_RAM_WORDS);
  CHECK(halfwords[2 * RAM_ADDRESS_3] == HIGH_HALF);
  CHECK(halfwords[2 * RAM_ADDRESS_3 + 1] == LOW_HALF);
  CHECK(WrittenMicrocode::writtenWords(ram) == 1);
}

TEST_SUITE_END();
