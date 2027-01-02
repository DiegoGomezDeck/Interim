#include "AssembledMicrocode.hpp"


AssembledMicrocode::AssembledMicrocode(const std::vector<unsigned int>& words, const std::vector<unsigned short>& constants, int instructionCount, int constantCount, int constantRoom) :
  _words(words),
  _constants(constants),
  _instructionCount(instructionCount),
  _constantCount(constantCount),
  _constantRoom(constantRoom)
{
}

unsigned int AssembledMicrocode::word(int address) const {
  return _words.at((size_t) address);
}

unsigned short AssembledMicrocode::constant(int address) const {
  return _constants.at((size_t) address);
}

int AssembledMicrocode::instructionCount() const {
  return _instructionCount;
}

int AssembledMicrocode::constantCount() const {
  return _constantCount;
}

int AssembledMicrocode::constantRoom() const {
  return _constantRoom;
}
