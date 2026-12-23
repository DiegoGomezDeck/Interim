#include "UTILOUT.hpp"


UTILOUT::UTILOUT(IOArea* devices) :
  _devices(devices),
  _noDevice(),
  _noCycleClock(),
  _device(&_noDevice),
  _clock(&_noCycleClock)
{
}

bool UTILOUT::isUTILOUT(int address) {
  return address == ADDRESS;
}

void UTILOUT::plug(UtilityPortDevice* device, const CycleClock* clock) {
  _device = device;
  _clock  = clock;
}

unsigned short UTILOUT::read(int address) const {
  return _devices->read(address);
}

void UTILOUT::write(int address, unsigned short word) {
  if (isUTILOUT(address)) {
    _device->outputLatched(_clock->cycles(), word);
  } else {
    _devices->write(address, word);
  }
}
