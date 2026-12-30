#include "AssembledPROMs.hpp"

#include "cpu/AltoIIConstantPROMs.hpp"
#include "cpu/AltoIIMicrocodePROMs.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/OldDispatchPROMChip.hpp"
#include "words/Bits.hpp"


static const int          NIBBLE_BITS            = 4;
static const unsigned int NIBBLE                 = 0xFu;
static const int          MICROWORD_BITS         = 32;
static const int          CONSTANT_BITS          = 16;
static const int          CONSTANTS              = 256;
static const int          DISPATCHES             = 256;
static const int          CONSTANT_PROMS         = 4;
static const int          CONSTANT_ADDRESS_LINES = 8;
static const int          LINE_OF_BIT[]          = {7, 2, 1, 0, 3, 4, 5, 6};

AssembledPROMs::AssembledPROMs(const AssembledMicrocode& microcode) :
  _images()
{
  burnMicroInstructions(microcode);
  burnConstants(microcode);
  burnEmptyDispatch();
}

void AssembledPROMs::burnMicroInstructions(const AssembledMicrocode& microcode) {
  const AltoIIMicrocodePROMs chips;
  for (int prom = 0; prom < chips.proms(); prom++) {
    const int                   shift = MICROWORD_BITS - NIBBLE_BITS - chips.firstBit(prom);
    std::vector<unsigned char>& image = _images[chips.prom(prom)];
    image.resize((size_t) chips.nibbles());
    for (int address = 0; address < chips.nibbles(); address++) {
      const unsigned int dataLines = microcode.word(address) ^ ~MicroInstruction::INVERTED_BITS;
      image[(size_t) (~address & (chips.nibbles() - 1))] = (unsigned char) (dataLines >> shift & NIBBLE);
    }
  }
}

void AssembledPROMs::burnConstants(const AssembledMicrocode& microcode) {
  const AltoIIConstantPROMs chips;
  for (int prom = 0; prom < CONSTANT_PROMS; prom++) {
    const int                   shift = CONSTANT_BITS - NIBBLE_BITS - NIBBLE_BITS * prom;
    std::vector<unsigned char>& image = _images[chips.prom(prom)];
    image.resize((size_t) CONSTANTS);
    for (int address = 0; address < CONSTANTS; address++) {
      const unsigned int bits = Bits::reversed((unsigned int) microcode.constant(address) >> shift & NIBBLE, NIBBLE_BITS);
      image[(size_t) constantPROMAddress(address)] = (unsigned char) (~bits & NIBBLE);
    }
  }
}

void AssembledPROMs::burnEmptyDispatch() {
  _images[OldDispatchPROMChip().prom()] = std::vector<unsigned char>((size_t) DISPATCHES, 0);
}

int AssembledPROMs::constantPROMAddress(int address) {
  int lines = 0;
  for (int bit = 0; bit < CONSTANT_ADDRESS_LINES; bit++) {
    lines |= (address >> bit & 1) << LINE_OF_BIT[bit];
  }
  return lines;
}

std::vector<std::string> AssembledPROMs::names() const {
  std::vector<std::string> names;
  for (const std::pair<const std::string, std::vector<unsigned char>>& image : _images) {
    names.push_back(image.first);
  }
  return names;
}

int AssembledPROMs::size(const std::string& prom) const {
  return (int) _images.at(prom).size();
}

unsigned int AssembledPROMs::read(const std::string& prom, int address) const {
  return _images.at(prom).at((size_t) address);
}
