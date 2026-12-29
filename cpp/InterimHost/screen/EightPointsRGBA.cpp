#include "EightPointsRGBA.hpp"

#include "SharedConversions.hpp"


EightPointsRGBA::EightPointsRGBA() :
  _bytes()
{
  _bytes.reserve(SharedConversions::toIndex(BYTE_VALUES * POINTS * RGBA_BYTES));
  for (int bits = 0; bits < BYTE_VALUES; bits++) {
    addPoints(bits);
  }
}

void EightPointsRGBA::addPoints(int bits) {
  for (int x = 0; x < POINTS; x++) {
    addPoint((bits & (LEFTMOST_BIT >> x)) != 0 ? BLACK : WHITE);
  }
}

void EightPointsRGBA::addPoint(unsigned char shade) {
  _bytes.push_back(shade);
  _bytes.push_back(shade);
  _bytes.push_back(shade);
  _bytes.push_back(OPAQUE);
}

const unsigned char* EightPointsRGBA::of(int bits) const {
  return &_bytes[SharedConversions::toIndex(bits * POINTS * RGBA_BYTES)];
}
