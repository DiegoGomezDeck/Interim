#include "Fade.hpp"


Fade::Fade(double loudness, double seconds, int framesPerSecond) :
  _frames(seconds * framesPerSecond),
  _loudness(loudness)
{
}

double Fade::next(bool isHeard) {
  _loudness += ((isHeard ? 1 : 0) - _loudness) / _frames;
  return _loudness;
}
