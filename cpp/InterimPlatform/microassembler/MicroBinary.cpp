#include "MicroBinary.hpp"

#include "cpu/MicroInstruction.hpp"
#include "words/Bits.hpp"


enum Block {
  END    = 0,
  DATA   = 1,
  PLACE  = 2,
  MEMORY = 4,
  NAME   = 5
};

static const int FIRST_LINE     = 5;
static const int BYTE_BITS      = 8;
static const int BYTE           = 0xFF;
static const int HALF_BITS      = 16;
static const int HALF           = 0xFFFF;
static const int DIGITS         = 8;
static const int DIGIT_BITS     = 4;
static const int DIGIT          = 0xF;
static const int WORD_IN_ROW    = 1;
static const int BUS_SOURCE_LOW = 0xE;

static int linesOfConstant(int address) {
  const int row = (int) Bits::reversed((unsigned int) (address >> DIGIT_BITS), DIGIT_BITS);
  return (address & BUS_SOURCE_LOW) << DIGIT_BITS | row << 1 | (address & WORD_IN_ROW);
}

static int linesOfMicroInstruction(int address) {
  return (address & ~BYTE) | (int) Bits::reversed((unsigned int) (~address & BYTE), BYTE_BITS);
}

static unsigned int withDigitsReversed(unsigned int word) {
  unsigned int reversed = 0;
  for (int digit = 0; digit < DIGITS; digit++) {
    const int shift = digit * DIGIT_BITS;
    reversed |= Bits::reversed(word >> shift & DIGIT, DIGIT_BITS) << shift;
  }
  return reversed;
}

MicroBinary::MicroBinary() :
  _bytes()
{
}

void MicroBinary::write(int word) {
  _bytes += (char) (word >> BYTE_BITS & BYTE);
  _bytes += (char) (word & BYTE);
}

void MicroBinary::write(const std::string& name) {
  _bytes += name;
  _bytes.append(name.size() % 2 == 0 ? 2 : 1, '\0');
}

void MicroBinary::writeAddress(int memory, int lines) {
  write(PLACE);
  write(memory);
  write(lines);
}

void MicroBinary::defineMemory(int memory, int bits, const std::string& name) {
  write(MEMORY);
  write(memory);
  write(bits);
  write(name);
}

void MicroBinary::writeConstant(int address, unsigned short constant) {
  writeAddress(CONSTANTS, linesOfConstant(address));
  write(DATA);
  write(0);
  write(~constant);
}

void MicroBinary::writeMicroInstruction(int address, unsigned int word) {
  const int          highHalf = (int) (word >> HALF_BITS);
  const unsigned int lines    = withDigitsReversed(word ^ MicroInstruction::INVERTED_BITS);
  writeAddress(MICROINSTRUCTIONS, linesOfMicroInstruction(address));
  write(DATA);
  write(highHalf + FIRST_LINE);
  write((int) (lines >> HALF_BITS));
  write((int) (lines & HALF));
}

void MicroBinary::name(int memory, int place, const std::string& name) {
  write(NAME);
  write(memory);
  write(place);
  write(name);
}

std::string MicroBinary::bytes() const {
  MicroBinary ended(*this);
  ended.write(END);
  return ended._bytes;
}
