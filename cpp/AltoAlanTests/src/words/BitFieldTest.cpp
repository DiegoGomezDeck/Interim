#include "doctest.h"

#include "words/BitField.hpp"


TEST_CASE("BitField at offset 0 extracts the lowest bits of its width") {
  const BitField lowNibble = BitField(0, 4);
  CHECK(lowNibble.extractFrom(0xABCDu) == 0xD);
}

TEST_CASE("BitField at an offset extracts the bits of its width starting at that bit") {
  const BitField middleByte = BitField(4, 8);
  CHECK(middleByte.extractFrom(0xABCDu) == 0xBC);
}

TEST_CASE("BitField reads the top bits of a word logically: bit 31 does not spread") {
  const BitField topFiveBits = BitField(27, 5);
  CHECK(topFiveBits.extractFrom(0xFFFFFFFFu) == 0x1F);
  CHECK(topFiveBits.extractFrom(0x80000000u) == 0x10);
  CHECK(topFiveBits.extractFrom(0x07FFFFFFu) == 0x00);
}

TEST_CASE("BitField is set in a word when any of its bits is one") {
  const BitField bitEleven = BitField(11, 1);
  CHECK(bitEleven.isSetIn(0x00000800u));
  CHECK_FALSE(bitEleven.isSetIn(0xFFFFF7FFu));
}
