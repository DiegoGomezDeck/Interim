#include "doctest.h"

#include "cpu/MicroInstructionField.hpp"


TEST_CASE("MicroInstructionField at offset 0 extracts the lowest bits of its width from the 32-bit microinstruction word") {
  const MicroInstructionField next = MicroInstructionField(0, 10);
  CHECK(next.extractFrom(0xFFFFFFFFu) == 01777);
  CHECK(next.extractFrom(0xFFFFFC00u) == 0);
}

TEST_CASE("MicroInstructionField at an offset extracts the bits of its width starting at that bit") {
  const MicroInstructionField f2 = MicroInstructionField(12, 4);
  CHECK(f2.extractFrom(0x0000A000u) == 0xA);
  CHECK(f2.extractFrom(0xFFFF0FFFu) == 0x0);
}

TEST_CASE("MicroInstructionField reads the top bits of the 32-bit word logically: bit 31 does not spread") {
  const MicroInstructionField rselect = MicroInstructionField(27, 5);
  CHECK(rselect.extractFrom(0xFFFFFFFFu) == 0x1F);
  CHECK(rselect.extractFrom(0x80000000u) == 0x10);
  CHECK(rselect.extractFrom(0x07FFFFFFu) == 0x00);
}

TEST_CASE("MicroInstructionField is set in a word when any of its bits is one") {
  const MicroInstructionField loadT = MicroInstructionField(11, 1);
  CHECK(loadT.isSetIn(0x00000800u));
  CHECK_FALSE(loadT.isSetIn(0xFFFFF7FFu));
}

TEST_CASE("MicroInstructionField makes the word that holds a value in its bits and zeros elsewhere, the word extractFrom reads the value back from") {
  const MicroInstructionField f1 = MicroInstructionField(16, 4);
  CHECK(f1.wordOf(013) == 0x000B0000u);
  CHECK(f1.extractFrom(f1.wordOf(017)) == 017);
}
