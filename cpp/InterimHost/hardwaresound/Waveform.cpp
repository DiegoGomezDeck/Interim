#include "Waveform.hpp"

#include "SharedConversions.hpp"


Waveform::Waveform(const std::vector<Tone>& tones) :
  _points()
{
  for (int point = 0; point < POINTS; point++) {
    double sum = 0;
    for (const Tone& tone : tones) {
      sum += tone.at((double) point / POINTS);
    }
    _points.push_back(sum);
  }
}

double Waveform::at(double turn) const {
  return _points[SharedConversions::toIndex(SharedConversions::truncated(turn * POINTS))];
}
