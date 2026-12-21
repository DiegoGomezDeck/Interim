#include "doctest.h"

#include "words/Conversions.hpp"

#include <string>


TEST_CASE("Conversions makes an unsigned int with the same 32 bits as an int, two's complement for negative values") {
  CHECK(Conversions::toUnsignedInt(013)        == 013u);
  CHECK(Conversions::toUnsignedInt(0x7FFFFFFF) == 0x7FFFFFFFu);
  CHECK(Conversions::toUnsignedInt(-1)         == 0xFFFFFFFFu);
}

TEST_CASE("Conversions makes an unsigned short with the low 16 bits of an int") {
  CHECK(Conversions::toUnsignedShort(0x1234)  == 0x1234);
  CHECK(Conversions::toUnsignedShort(0x12345) == 0x2345);
  CHECK(Conversions::toUnsignedShort(-1)      == 0xFFFF);
}

TEST_CASE("Conversions makes an int with the same 32 bits as an unsigned int, negative from bit 31 on") {
  CHECK(Conversions::toInt(013u)        == 013);
  CHECK(Conversions::toInt(0x7FFFFFFFu) == 0x7FFFFFFF);
  CHECK(Conversions::toInt(0xFFFFFFFFu) == -1);
}

TEST_CASE("Conversions makes an unsigned short with the low 16 bits of a long long") {
  CHECK(Conversions::lowWordOf(0x1234LL)         == 0x1234);
  CHECK(Conversions::lowWordOf(0x123456789ABCLL) == 0x9ABC);
  CHECK(Conversions::lowWordOf(-1LL)             == 0xFFFF);
}

TEST_CASE("Conversions makes an int with the low 32 bits of a long long, the whole value when it fits") {
  CHECK(Conversions::lowIntOf(359LL)         == 359);
  CHECK(Conversions::lowIntOf(-1LL)          == -1);
  CHECK(Conversions::lowIntOf(0x100000005LL) == 5);
}

TEST_CASE("Conversions gives the length of a text as an int and the code of each of its characters, from 0 to 255") {
  const std::string text = "A\xE9";
  CHECK(Conversions::lengthOf(text)  == 2);
  CHECK(Conversions::codeAt(text, 0) == 'A');
  CHECK(Conversions::codeAt(text, 1) == 0xE9);
}

TEST_CASE("Conversions makes the character of a code from 0 to 255") {
  CHECK(Conversions::characterOf('A')  == 'A');
  CHECK(Conversions::characterOf(0xE9) == '\xE9');
}
