#ifndef HostPointer_hpp
#define HostPointer_hpp

#include "input/MouseFollower.hpp"
#include "input/MouseLocation.hpp"
#include "input/Pointer.hpp"


class HostPointer : public Pointer {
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

  void moveTo(int x, int y) override;

  void yieldMouse() override;

};


#endif
