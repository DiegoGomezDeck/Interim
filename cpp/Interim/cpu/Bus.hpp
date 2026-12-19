#ifndef Bus_hpp
#define Bus_hpp

#include "cpu/BusSource.hpp"
#include "cpu/IdleMouse.hpp"
#include "cpu/Mouse.hpp"


class Bus {
public:
  static const unsigned short UNDRIVEN = 0177777;

private:
  static const unsigned short ZERO       = 0;
  static const unsigned short IDLE_MOUSE = 0177760;

  IdleMouse _idleMouse;
  Mouse*    _mouse;

public:
  Bus();

  void connectMouse(Mouse* mouse);

  unsigned short drive(BusSource bs, unsigned short r);

};


#endif
