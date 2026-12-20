#include "AltoIInputDevices.hpp"

#include "input/UTILIN.hpp"
#include "input/XBUS.hpp"


AltoIInputDevices::AltoIInputDevices() :
  InputDevices(UTILIN::ALTO_I_IDLE)
{
}

unsigned short AltoIInputDevices::read(int address) const {
  if (XBUS::isXBUS(address)) {
    return UNMAPPED;
  }
  return InputDevices::read(address);
}
