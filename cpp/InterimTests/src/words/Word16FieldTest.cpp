#include "doctest.h"

#include "words/Word16Field.hpp"


TEST_CASE("Word16Field at offset 0 extracts the lowest bits of its width from a 16-bit word") {
  const Word16Field lowNibble = Word16Field(0, 4);
  CHECK(lowNibble.extractFrom(0xABCD) == 0xD);
}

TEST_CASE("Word16Field at an offset extracts the bits of its width starting at that bit") {
  const Word16Field middleByte = Word16Field(4, 8);
  CHECK(middleByte.extractFrom(0xABCD) == 0xBC);
}

TEST_CASE("Word16Field reads the top bits of a word logically: bit 0, the sign, does not spread") {
  const Word16Field topFiveBits = Word16Field(11, 5);
  CHECK(topFiveBits.extractFrom(0xFFFF) == 0x1F);
  CHECK(topFiveBits.extractFrom(0x8000) == 0x10);
  CHECK(topFiveBits.extractFrom(0x07FF) == 0x00);
}

TEST_CASE("Word16Field is set in a word when any of its bits is one") {
  const Word16Field bitFour = Word16Field(11, 1);
  CHECK(bitFour.isSetIn(0x0800));
  CHECK_FALSE(bitFour.isSetIn(0xF7FF));
}

TEST_CASE("Word16Field gives the word that holds a value in its bits and zeros in the others") {
  const Word16Field middleByte = Word16Field(4, 8);
  CHECK(middleByte.wordOf(0xBC) == 0x0BC0);
}
