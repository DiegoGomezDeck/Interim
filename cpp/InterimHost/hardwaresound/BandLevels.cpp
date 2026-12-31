#include "BandLevels.hpp"

#include "SharedConversions.hpp"
#include "hardwaresound/SoundMath.hpp"


const std::vector<double> BandLevels::EDGES = { 125, 250, 500, 1000, 2000, 4000, 8000, 11000 };

BandLevels::BandLevels(const std::vector<double>& decibels) :
  _levels()
{
  for (const double value : decibels) {
    _levels.push_back(SoundMath::decibels(value));
  }
}

double BandLevels::level(int band) const {
  return _levels[SharedConversions::toIndex(band)];
}
