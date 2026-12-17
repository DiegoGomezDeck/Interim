#include "AudioDAC.hpp"

#include <stddef.h>


AudioDAC::AudioDAC(IOArea* devices) :
  _devices(devices),
  _audioSink(NULL)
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
