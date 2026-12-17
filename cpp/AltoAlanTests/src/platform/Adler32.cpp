#include "Adler32.hpp"


Adler32::Adler32() :
  _a(1),
  _b(0)
{
}

void Adler32::add(const std::vector<unsigned char>& bytes) {
  for (const unsigned char byte : bytes) {
    _a = (_a + byte) % MODULUS;
    _b = (_b + _a) % MODULUS;
  }
}

unsigned int Adler32::value() const {
  return (_b << SUM_SHIFT) | _a;
}
