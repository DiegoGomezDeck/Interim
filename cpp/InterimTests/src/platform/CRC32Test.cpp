#include "doctest.h"

#include "platform/CRC32.hpp"

#include <string>
#include <vector>


static std::vector<unsigned char> bytesOf(const std::string& text) {
  return std::vector<unsigned char>(text.begin(), text.end());
}

TEST_CASE("CRC32 is the CRC of PNG chunks and zlib (ISO 3309): its check value for \"123456789\" is CBF43926 hex") {
  const unsigned int checkValue = 0xCBF43926u;
  CRC32              crc;
  crc.add(bytesOf("123456789"));
  CHECK(crc.value() == checkValue);
}

TEST_CASE("CRC32 of nothing is 0, and adding bytes in pieces gives the CRC of the whole (IEND's CRC is AE426082 hex)") {
  const unsigned int iendCRC = 0xAE426082u;
  CRC32              crc;
  CHECK(crc.value() == 0u);
  crc.add(bytesOf("IE"));
  crc.add(bytesOf("ND"));
  CHECK(crc.value() == iendCRC);
}
