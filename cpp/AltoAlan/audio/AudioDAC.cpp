#include "AudioDAC.hpp"


AudioDAC::AudioDAC(IOArea* devices) :
  _devices(devices)
{
}

unsigned short AudioDAC::read(int address) const {
  return _devices->read(address);
}

void AudioDAC::write(int address, unsigned short word) {
  _devices->write(address, word);
}
