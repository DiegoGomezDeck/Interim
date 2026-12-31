#include "ShapedNoise.hpp"

#include "SharedConversions.hpp"
#include "hardwaresound/SoundMath.hpp"

#include <cmath>


ShapedNoise::ShapedNoise(const std::vector<double>& decibels, int seed, int framesPerSecond) :
  _bandLevels(decibels),
  _white(seed),
  _bands(),
  _edges(),
  _gains()
{
  for (int band = 0; band < SharedConversions::toInt(decibels.size()); band++) {
    const double low  = BandLevels::EDGES[SharedConversions::toIndex(band)];
    const double high = BandLevels::EDGES[SharedConversions::toIndex(band + 1)];
    _bands.push_back(new BandPass(low, high, framesPerSecond));
    _edges.push_back(new BandPass(low, high, framesPerSecond));
    _gains.push_back(_bandLevels.level(band) * gainFor(low, high, framesPerSecond));
  }
}

ShapedNoise::~ShapedNoise() {
  for (const BandPass* band : _bands) {
    delete band;
  }
  for (const BandPass* edge : _edges) {
    delete edge;
  }
}

double ShapedNoise::gainFor(double low, double high, int framesPerSecond) {
  const double passed = SoundMath::TURN / 8 * (high - low) / (framesPerSecond / 2.0);
  return std::sqrt(3 / passed);
}

double ShapedNoise::next() {
  const double white = _white.next();
  double       sum   = 0;
  for (int band = 0; band < SharedConversions::toInt(_bands.size()); band++) {
    const double passed = _bands[SharedConversions::toIndex(band)]->next(white);
    sum += _edges[SharedConversions::toIndex(band)]->next(passed) * _gains[SharedConversions::toIndex(band)];
  }
  return sum;
}
