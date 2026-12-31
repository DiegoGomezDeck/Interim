#include "SoundMixer.hpp"

#include <algorithm>


SoundMixer::SoundMixer(const std::vector<SoundSource*>& sources) :
  _sources(sources)
{
}

float SoundMixer::nextLevel() {
  float sum = 0.0f;
  for (SoundSource* source : _sources) {
    sum += source->nextLevel();
  }
  return playable(sum);
}

float SoundMixer::playable(float level) {
  return std::max(-LOUDEST, std::min(LOUDEST, level));
}
