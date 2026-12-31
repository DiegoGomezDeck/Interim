#include "WhiteNoise.hpp"

#include "SharedConversions.hpp"


WhiteNoise::WhiteNoise(int seed) :
  _state(seed)
{
}

double WhiteNoise::next() {
  _state = _state * MULTIPLIER % MODULUS;
  return 2.0 * SharedConversions::toDouble(_state) / MODULUS - 1.0;
}
