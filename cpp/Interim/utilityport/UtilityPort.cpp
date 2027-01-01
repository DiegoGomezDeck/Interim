#include "UtilityPort.hpp"

#include "input/UTILIN.hpp"
#include "words/Word16.hpp"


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
  const unsigned short word = _devices->read(address);
  return UTILIN::isUTILIN(address) ? Word16::fromInt(word & _device->inputLines(_clock->cycles())) : word;
}

void UtilityPort::write(int address, unsigned short word) {
  if (isUTILOUT(address)) {
    _device->outputLatched(_clock->cycles(), word);
  } else {
    _devices->write(address, word);
  }
}
