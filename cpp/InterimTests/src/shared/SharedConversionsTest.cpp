#include "doctest.h"

#include "SharedConversions.hpp"


TEST_CASE("SharedConversions makes the index of a list or a text from an int, and the int back from an index") {
  CHECK(SharedConversions::toIndex(0)          == 0u);
  CHECK(SharedConversions::toIndex(0x7FFFFFFF) == 0x7FFFFFFFu);
  CHECK(SharedConversions::toInt((size_t) 42)  == 42);
}

TEST_CASE("SharedConversions tells a control character of ASCII from a printable one and from the bytes above 127 of UTF-8") {
  CHECK(SharedConversions::isControl('\x1F'));
  CHECK(SharedConversions::isControl('\0'));
  CHECK_FALSE(SharedConversions::isControl(' '));
  CHECK_FALSE(SharedConversions::isControl('\xC3'));
}

TEST_CASE("SharedConversions gives the character of a code from 0 to 255") {
  CHECK(SharedConversions::charOf(65)   == 'A');
  CHECK(SharedConversions::charOf(0xC3) == '\xC3');
}

TEST_CASE("SharedConversions gives the low byte of an int") {
  CHECK(SharedConversions::toByte(0x1FE) == 0xFE);
  CHECK(SharedConversions::toByte(7)     == 7);
}

TEST_CASE("SharedConversions truncates a double to the int nearer to zero") {
  CHECK(SharedConversions::truncated(2.9)  == 2);
  CHECK(SharedConversions::truncated(-2.9) == -2);
  CHECK(SharedConversions::truncated(7)    == 7);
}

TEST_CASE("SharedConversions gives the double of a count of cycles") {
  CHECK(SharedConversions::toDouble(5882353000LL) == 5882353000.0);
}

TEST_CASE("SharedConversions narrows a double to the float nearest to it") {
  CHECK(SharedConversions::toFloat(0.5) == 0.5f);
  CHECK(SharedConversions::toFloat(0.1) == 0.1f);
}
