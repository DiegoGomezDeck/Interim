#include "MuConstants.hpp"

#include "words/Word16.hpp"

#include <stdexcept>


MuConstants::MuConstants() :
  _memory({{ZERO, Word16::fromInt(0)}})
{
}

int MuConstants::addressOf(int constant) {
  return firstFreeOrHolding(constant, 0, 1);
}

int MuConstants::addressOfMask(int constant, int busSource) {
  if (busSource < FIRST_MASK || busSource >= BUS_SOURCES) {
    throw std::invalid_argument("a mask constant goes with a bus source from 4 to 7");
  }
  return firstFreeOrHolding(constant, busSource, BUS_SOURCES);
}

int MuConstants::firstFreeOrHolding(int constant, int start, int step) {
  for (int address = start; address < COUNT; address += step) {
    if (_memory.insert({address, Word16::fromInt(constant)}).first->second == constant) {
      return address;
    }
  }
  throw std::invalid_argument("no room for one more constant");
}

int MuConstants::count() const {
  return (int) _memory.size();
}

const std::map<int, unsigned short>& MuConstants::places() const {
  return _memory;
}

std::vector<unsigned short> MuConstants::memory() const {
  std::vector<unsigned short> memory((size_t) COUNT, Word16::fromInt(~0));
  for (const std::pair<const int, unsigned short>& constant : _memory) {
    memory[(size_t) constant.first] = constant.second;
  }
  return memory;
}
