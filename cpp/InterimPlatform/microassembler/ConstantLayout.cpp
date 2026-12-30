#include "ConstantLayout.hpp"

#include "words/Word16.hpp"

#include <stdexcept>


ConstantLayout::ConstantLayout() :
  _addresses()
{
}

int ConstantLayout::addressOf(unsigned short constant) {
  const std::map<unsigned short, int>::const_iterator found = _addresses.find(constant);
  if (found != _addresses.end()) {
    return found->second;
  }
  if (count() == RSELECTS_BESIDE_REFRESH * UNMASKED_SOURCES) {
    throw std::invalid_argument("no room for one more constant");
  }
  const int address = count() / UNMASKED_SOURCES * SOURCE_VALUES + count() % UNMASKED_SOURCES;
  _addresses[constant] = address;
  return address;
}

int ConstantLayout::count() const {
  return (int) _addresses.size();
}

std::vector<unsigned short> ConstantLayout::memory() const {
  std::vector<unsigned short> memory(CONSTANTS, Word16::fromInt(~0));
  for (const std::pair<const unsigned short, int>& constant : _addresses) {
    memory[(size_t) constant.second] = constant.first;
  }
  return memory;
}
