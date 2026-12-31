#include "FocusLoudness.hpp"

#include "SharedConversions.hpp"
#include "hardwaresound/SoundMath.hpp"


FocusLoudness::FocusLoudness() :
  _others(SharedConversions::toFloat(SoundMath::decibels(OTHERS))),
  _focused(0)
{
}

void FocusLoudness::focus(int alto) {
  _focused = alto;
}

float FocusLoudness::of(int alto) const {
  return alto == _focused ? 1.0f : _others;
}
