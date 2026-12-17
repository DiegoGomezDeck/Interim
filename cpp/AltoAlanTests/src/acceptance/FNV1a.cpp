#include "FNV1a.hpp"


static const unsigned int FNV_OFFSET = 0x811C9DC5u;
static const unsigned int FNV_PRIME  = 0x01000193u;
static const int          BYTE_BITS  = 8;
static const unsigned int BYTE       = 0xFFu;
static const int          WORD16     = 2;

FNV1a::FNV1a() :
  _hash(FNV_OFFSET)
{
}

void FNV1a::add(unsigned int word, int bytes) {
  for (int byte = bytes - 1; byte >= 0; byte--) {
    _hash = (_hash ^ ((word >> (BYTE_BITS * byte)) & BYTE)) * FNV_PRIME;
  }
}

void FNV1a::addWord16(unsigned short word) {
  add(word, WORD16);
}

unsigned int FNV1a::hash() const {
  return _hash;
}
