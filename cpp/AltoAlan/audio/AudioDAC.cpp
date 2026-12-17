#include "AudioDAC.hpp"


AudioDAC::AudioDAC(IOArea* devices) :
  _devices(devices),
  _noAudioSink(),
  _audioSink(&_noAudioSink)
{
}

bool AudioDAC::isDAC(int address) {
  return address == ADDRESS;
}

void AudioDAC::connect(AudioSink* audioSink) {
  _audioSink = audioSink;
}

unsigned short AudioDAC::read(int address) const {
  return _devices->read(address);
}

void AudioDAC::write(int address, unsigned short word) {
  if (isDAC(address)) {
    _audioSink->writeSample(word);
  } else {
    _devices->write(address, word);
  }
}
