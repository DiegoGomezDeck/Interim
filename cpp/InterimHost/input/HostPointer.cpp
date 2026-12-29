#include "HostPointer.hpp"

#include "SharedMath.hpp"

#include <algorithm>


HostPointer::HostPointer(const MouseLocation* location, MouseFollower* follower, int screenWidth, int screenHeight) :
  _location(location),
  _follower(follower),
  _maxX(screenWidth - 1),
  _maxY(screenHeight - 1),
  _hasPlace(false),
  _hasYielded(false),
  _x(0),
  _y(0),
  _mouseX(0),
  _mouseY(0)
{
}

// Shares out the mouse's way to the edge over the pointer's, so both arrive together.
double HostPointer::movedAlong(double mouse, int from, int to, int max) {
  if (to > from) {
    return mouse + (to - from) * (max - mouse) / (max - from);
  }
  if (to < from) {
    return mouse * to / from;
  }
  return mouse;
}

void HostPointer::placeAt(int x, int y) {
  _mouseX   = x;
  _mouseY   = y;
  _hasPlace = true;
}

void HostPointer::takeMouseBack() {
  _mouseX     = std::clamp(_location->x(), 0, _maxX);
  _mouseY     = std::clamp(_location->y(), 0, _maxY);
  _hasYielded = false;
}

void HostPointer::moveTo(int x, int y) {
  if (_hasPlace && x == _x && y == _y) {
    return;
  }
  if (!_hasPlace) {
    placeAt(x, y);
  }
  else {
    if (_hasYielded) {
      takeMouseBack();
    }
    _mouseX = movedAlong(_mouseX, _x, x, _maxX);
    _mouseY = movedAlong(_mouseY, _y, y, _maxY);
  }
  _x = x;
  _y = y;
  _follower->follow(SharedMath::roundToInt(_mouseX), SharedMath::roundToInt(_mouseY));
}

void HostPointer::yieldMouse() {
  _hasYielded = true;
  _follower->stop();
}
