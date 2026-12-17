#include "doctest.h"

#include "words/Word16.hpp"


TEST_CASE("Word16 built from an int keeps its low 16 bits") {
  CHECK(Word16::fromInt(0x12345) == 0x2345);
  CHECK(Word16::fromInt(-1) == 0xFFFF);
}

TEST_CASE("Word16 add wraps around at 0x10000") {
  CHECK(Word16::add(0x1234, 0x0101) == 0x1335);
  CHECK(Word16::add(0xFFFF, 0x0001) == 0x0000);
}

TEST_CASE("Word16 add carries out only past 0xFFFF") {
  CHECK_FALSE(Word16::carryOfAdd(0xFFFE, 0x0001));
  CHECK(Word16::carryOfAdd(0xFFFF, 0x0001));
}

TEST_CASE("Word16 shift right is logical: the sign bit does not spread") {
  CHECK(Word16::shiftRight(0x8001, 1) == 0x4000);
  CHECK(Word16::shiftRight(0xFFFF, 15) == 0x0001);
}

TEST_CASE("Word16 shift left drops the bits pushed past bit 15") {
  CHECK(Word16::shiftLeft(0x0001, 4) == 0x0010);
  CHECK(Word16::shiftLeft(0x8001, 1) == 0x0002);
}

TEST_CASE("Word16 compares words as unsigned: 0x8000 is above 0x7FFF") {
  CHECK(Word16::isBelow(0x7FFF, 0x8000));
  CHECK_FALSE(Word16::isBelow(0x8000, 0x7FFF));
  CHECK_FALSE(Word16::isBelow(0x1234, 0x1234));
}

TEST_CASE("Word16 signed view reads bit 15 as the two's complement sign") {
  CHECK(Word16::toSigned(0x7FFF) == 32767);
  CHECK(Word16::toSigned(0x8000) == -32768);
  CHECK(Word16::toSigned(0xFFFF) == -1);
}

TEST_CASE("Word16 is negative exactly when bit 15 is set") {
  CHECK_FALSE(Word16::isNegative(0x7FFF));
  CHECK(Word16::isNegative(0x8000));
}

TEST_CASE("Word16 built from an unsigned int keeps its low 16 bits, also with bit 31 set") {
  CHECK(Word16::fromUnsignedInt(0x12345678u) == 0x5678);
  CHECK(Word16::fromUnsignedInt(0xFFFFFFFFu) == 0xFFFF);
  CHECK(Word16::fromUnsignedInt(0x80000000u) == 0x0000);
}

TEST_CASE("Word16 add with a carry in adds one more, as the 74181 does with its carry input set") {
  CHECK(Word16::addWithCarry(0x1234, 0x0101, true) == 0x1336);
  CHECK(Word16::addWithCarry(0x1234, 0x0101, false) == 0x1335);
  CHECK(Word16::addWithCarry(0xFFFF, 0x0000, true) == 0x0000);
}

TEST_CASE("Word16 add with a carry in carries out when the carry in pushes the sum past 0xFFFF") {
  CHECK(Word16::carryOfAddWithCarry(0xFFFF, 0x0000, true));
  CHECK_FALSE(Word16::carryOfAddWithCarry(0xFFFF, 0x0000, false));
  CHECK_FALSE(Word16::carryOfAddWithCarry(0xFFFE, 0x0000, true));
}

TEST_CASE("Word16 complement inverts every one of the 16 bits") {
  CHECK(Word16::complement(0x0000) == 0xFFFF);
  CHECK(Word16::complement(0x1234) == 0xEDCB);
}

TEST_CASE("Word16 cycle left brings the bits pushed past bit 15 back in at bit 0") {
  CHECK(Word16::cycleLeft(0x8001, 1) == 0x0003);
  CHECK(Word16::cycleLeft(0x1234, 8) == 0x3412);
  CHECK(Word16::cycleLeft(0x1234, 4) == 0x2341);
}
