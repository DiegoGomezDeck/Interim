#ifndef IdleMouse_hpp
#define IdleMouse_hpp

#include "cpu/Mouse.hpp"


class IdleMouse : public Mouse {
private:
  static const int NO_MOTION = 0;

public:
  int readMouse();

};


#endif
