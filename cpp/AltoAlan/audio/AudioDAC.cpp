#include "AudioDAC.hpp"


AudioDAC::AudioDAC(IOArea* devices) :
  _devices(devices),
  _noAudioSink(),
  _noCycleClock(),
  _audioSink(&_noAudioSink),
  _clock(&_noCycleClock)
{
}

bool AudioDAC::isDAC(int address) {
  return address == ADDRESS;
}

void AudioDAC::connect(AudioSink* audioSink, const CycleClock* clock) {
  _audioSink = audioSink;
  _clock     = clock;
}

unsigned short AudioDAC::read(int address) const {
  return _devices->read(address);
}

void AudioDAC::write(int address, unsigned short word) {
  if (isDAC(address)) {
    _audioSink->writeSample(_clock->cycles(), word);
  } else {
    _devices->write(address, word);
  }
}
