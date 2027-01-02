#include "doctest.h"

#include "microassembler/MicroBinary.hpp"

#include <string>


static std::string bytes(std::initializer_list<int> words) {
  std::string bytes;
  for (const int word : words) {
    bytes += (char) (word >> 8);
    bytes += (char) word;
  }
  return bytes;
}

TEST_CASE("MicroBinary is only its end when nothing is written") {
  CHECK(MicroBinary().bytes() == bytes({0}));
}

TEST_CASE("MicroBinary names a memory with its number and its width, and a place of it; a name takes whole words, with a 0 after it") {
  MicroBinary binary;
  binary.defineMemory(3, 16, "R");
  binary.defineMemory(1, 16, "AB");
  binary.name(3, 037, "ABC");
  CHECK(binary.bytes() == bytes({4, 3, 16, 'R' << 8, 4, 1, 16, 'A' << 8 | 'B', 0, 5, 3, 037, 'A' << 8 | 'B', 'C' << 8, 0}));
}

TEST_CASE("MicroBinary holds a constant as the PROMs do: inverted, and with the lines of its address in the order of the board") {
  MicroBinary binary;
  binary.writeConstant(1, 0000000);
  binary.writeConstant(0012, 0000002);
  binary.writeConstant(0020, 0177777);
  CHECK(binary.bytes() == bytes({2, 1, 0x01, 1, 0, 0xFFFF, 2, 1, 0xA0, 1, 0, 0xFFFD, 2, 1, 0x10, 1, 0, 0x0000, 0}));
}

TEST_CASE("MicroBinary holds a microinstruction as the PROMs do: with the bits of each digit and of the low address reversed") {
  MicroBinary binary;
  binary.writeMicroInstruction(0, 0x00088400);
  binary.writeMicroInstruction(01001, 0x12345678);
  CHECK(binary.bytes() == bytes({2, 2, 0x00FF, 1, 0x000D, 0x0000, 0x0000, 2, 2, 0x027F, 1, 0x1239, 0x84C3, 0xB4E1, 0}));
}
