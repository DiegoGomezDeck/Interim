#include "UtilityPort.hpp"


UtilityPort::UtilityPort(IOArea* devices) :
  _devices(devices),
  _noDevice(),
  _noCycleClock(),
  _device(&_noDevice),
  _clock(&_noCycleClock)
{
}

bool UtilityPort::isUTILOUT(int address) {
  return address == ADDRESS;
}

void UtilityPort::plug(UtilityPortDevice* device, const CycleClock* clock) {
  _device = device;
  _clock  = clock;
}

unsigned short UtilityPort::read(int address) const {
  return _devices->read(address);
}

void UtilityPort::write(int address, unsigned short word) {
  if (isUTILOUT(address)) {
    _device->outputLatched(_clock->cycles(), word);
  } else {
    _devices->write(address, word);
  }
}
