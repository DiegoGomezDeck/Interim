#include "doctest.h"

#include "platform/Adler32.hpp"

#include <string>
#include <vector>


static std::vector<unsigned char> bytesOf(const std::string& text) {
  return std::vector<unsigned char>(text.begin(), text.end());
}

TEST_CASE("Adler32 is zlib's checksum (RFC 1950): 1 for nothing, 11E60398 hex for \"Wikipedia\"") {
  const unsigned int wikipedia = 0x11E60398u;
  Adler32            adler;
  CHECK(adler.value() == 1u);
  adler.add(bytesOf("Wiki"));
  adler.add(bytesOf("pedia"));
  CHECK(adler.value() == wikipedia);
}

TEST_CASE("Adler32 reduces its sums modulo 65521 over long inputs") {
  const std::vector<unsigned char> ones(100000, 0xFF);
  Adler32                          adler;
  adler.add(ones);
  unsigned long long a = 1;
  unsigned long long b = 0;
  for (size_t i = 0; i < ones.size(); i++) {
    a = (a + 0xFF) % 65521;
    b = (b + a) % 65521;
  }
  CHECK(adler.value() == (unsigned int) ((b << 16) | a));
}
