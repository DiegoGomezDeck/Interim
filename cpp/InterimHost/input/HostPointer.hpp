#ifndef HostPointer_hpp
#define HostPointer_hpp

#include "input/MouseFollower.hpp"
#include "input/MouseLocation.hpp"


class HostPointer {
private:
  const MouseLocation* const _location;
  MouseFollower* const       _follower;
  const int                  _maxX;
  const int                  _maxY;

  bool   _hasPlace;
  bool   _hasYielded;
  int    _x;
  int    _y;
  double _mouseX;
  double _mouseY;

  static double movedAlong(double mouse, int from, int to, int max);

  void takeMouseBack();

  void placeAt(int x, int y);

public:
  HostPointer(const MouseLocation* location, MouseFollower* follower, int screenWidth, int screenHeight);

  void moveTo(int x, int y);

  void yieldMouse();

};


#endif
