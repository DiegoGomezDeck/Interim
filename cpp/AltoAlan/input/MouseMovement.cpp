#include "MouseMovement.hpp"


MouseMovement::MouseMovement() :
  _xSteps(0),
  _ySteps(0),
  _dx(0),
  _dy(0)
{
}

int MouseMovement::sign(int value) {
  if (value > 0) {
    return 1;
  }
  if (value < 0) {
    return -1;
  }
  return 0;
}

int MouseMovement::magnitude(int value) {
  return value < 0 ? -value : value;
}

void MouseMovement::start(int dx, int dy) {
  _xSteps = magnitude(dx);
  _ySteps = magnitude(dy);
  _dx     = sign(dx);
  _dy     = sign(dy);
}

bool MouseMovement::isDone() const {
  return _xSteps == 0 && _ySteps == 0;
}

bool MouseMovement::isDiagonal() const {
  return _dx != 0 && _dy != 0;
}

bool MouseMovement::movesX() const {
  return _dx != 0;
}

bool MouseMovement::movesY() const {
  return _dy != 0;
}

int MouseMovement::stepX() {
  const int code = _dx > 0 ? X_PLUS : X_MINUS;
  _xSteps--;
  if (_xSteps == 0) {
    _dx = 0;
  }
  return code;
}

int MouseMovement::stepY() {
  const int code = _dy > 0 ? Y_PLUS : Y_MINUS;
  _ySteps--;
  if (_ySteps == 0) {
    _dy = 0;
  }
  return code;
}
