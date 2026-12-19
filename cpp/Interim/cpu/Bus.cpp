#include "Bus.hpp"

#include "words/Word16.hpp"

#include <stdexcept>


Bus::Bus() :
  _idleMouse(),
  _mouse(&_idleMouse)
{
}

void Bus::connectMouse(Mouse* mouse) {
  _mouse = mouse;
}

unsigned short Bus::drive(BusSource bs, unsigned short r) {
  switch (bs) {
    case BusSource::READ_R:
      return r;
    case BusSource::LOAD_R:
      return ZERO;
    case BusSource::NONE:
      return UNDRIVEN;
    case BusSource::READ_MOUSE:
      return Word16::fromInt(IDLE_MOUSE | _mouse->readMouse());
    default:
      throw std::logic_error("bus source not emulated yet");
  }
}
