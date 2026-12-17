#include "CRC32.hpp"


CRC32::CRC32() :
  _register(ALL_ONES)
{
}

void CRC32::add(const std::vector<unsigned char>& bytes) {
  for (const unsigned char byte : bytes) {
    _register ^= byte;
    for (int bit = 0; bit < BYTE_BITS; bit++) {
      _register = (_register & 1u) != 0 ? (_register >> 1) ^ POLYNOMIAL : _register >> 1;
    }
  }
}

unsigned int CRC32::value() const {
  return _register ^ ALL_ONES;
}
