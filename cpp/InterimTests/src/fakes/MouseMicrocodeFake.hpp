#ifndef MouseMicrocodeFake_hpp
#define MouseMicrocodeFake_hpp

#include "cpu/Mouse.hpp"
#include "input/MouseHand.hpp"
#include "memory/XMMainMemory.hpp"

#include <algorithm>


class MouseMicrocodeFake {
private:
  static const int MOUSEX            = 0424;
  static const int MOUSEY            = 0425;
  static const int Y_MINUS           = 1;
  static const int Y_PLUS            = 2;
  static const int X_MINUS           = 3;
  static const int X_PLUS            = 6;
  static const int MRT_WAKEUP_CYCLES = 224;

  Mouse* const        _mouse;
  XMMainMemory* const _mainMemory;

  int dxOf(int bits) const {
    return bits == X_PLUS ? 1 : bits == X_MINUS ? -1 : 0;
  }

  int dyOf(int bits) const {
    return bits == Y_PLUS ? 1 : bits == Y_MINUS ? -1 : 0;
  }

public:
  int maxX;
  int steps;

  MouseMicrocodeFake(Mouse* mouse, XMMainMemory* mainMemory) :
    _mouse(mouse),
    _mainMemory(mainMemory),
    maxX(1000),
    steps(0)
  {
  }

  void poll(int polls) {
    for (int poll = 0; poll < polls; poll++) {
      const int bits = _mouse->readMouse();
      const int x    = (short) _mainMemory->read(MOUSEX) + dxOf(bits);
      const int y    = (short) _mainMemory->read(MOUSEY) + dyOf(bits);
      steps += bits != 0 ? 1 : 0;
      _mainMemory->write(MOUSEX, (unsigned short) std::min(x, maxX));
      _mainMemory->write(MOUSEY, (unsigned short) y);
    }
  }

  void pollAfterEachMRTWakeup(MouseHand* hand, int polls) {
    for (int wakeup = 0; wakeup < polls; wakeup++) {
      hand->elapse(MRT_WAKEUP_CYCLES);
      poll(1);
    }
  }

};


#endif
