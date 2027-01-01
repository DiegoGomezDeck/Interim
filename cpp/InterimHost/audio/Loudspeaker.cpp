#include "Loudspeaker.hpp"


Loudspeaker::Loudspeaker() :
  _noAudioSink(),
  _audioSink(&_noAudioSink),
  _isPushed(false)
{
}

void Loudspeaker::connect(AudioSink* audioSink) {
  _audioSink = audioSink;
}

void Loudspeaker::outputLatched(long long cycle, unsigned short word) {
  const bool isPushed = (word & UTILOUT_9) != 0;
  if (isPushed != _isPushed) {
    _isPushed = isPushed;
    _audioSink->writeSample(cycle, isPushed ? PUSHED : AT_REST);
  }
}

unsigned short Loudspeaker::inputLines(long long cycle) const {
  return UNDRIVEN;
}
