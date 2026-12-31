#include "Tone.hpp"

#include "hardwaresound/SoundMath.hpp"

#include <cmath>


Tone::Tone(int harmonic, double decibels) :
  _harmonic(harmonic),
  _decibels(decibels)
{
}

double Tone::at(double turn) const {
  return SoundMath::decibels(_decibels) * std::sqrt(2.0) * std::sin(SoundMath::TURN * _harmonic * turn);
}
