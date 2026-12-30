#include "CRC32.hpp"

#include <zlib.h>


CRC32::CRC32() :
  _value(0)
{
}

void CRC32::add(const std::vector<unsigned char>& bytes) {
  _value = (unsigned int) crc32(_value, bytes.data(), (unsigned int) bytes.size());
}

unsigned int CRC32::value() const {
  return _value;
}
