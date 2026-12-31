#include "AltoVoice.hpp"

#include <cmath>


AltoVoice::AltoVoice(int alto) :
  _alto(alto)
{
}

double AltoVoice::share() const {
  const double turns = _alto * GOLDEN_RATIO;
  return turns - std::floor(turns);
}

int AltoVoice::seedFrom(int seed) const {
  return seed + _alto * SEEDS_BETWEEN_ALTOS;
}

double AltoVoice::firstTurn() const {
  return share();
}

double AltoVoice::pace() const {
  const double share = this->share();
  return 1 + WIDEST_PACE * (share < 0.5 ? share : share - 1);
}
