#include "MouseMotion.hpp"


MouseMotion::MouseMotion() :
  _dx(0),
  _dy(0),
  _yTurn(false)
{
}

bool MouseMotion::isDiagonal() const {
  return _dx != 0 && _dy != 0;
}

int MouseMotion::alternateStep() {
  const bool stepsY = _yTurn;
  _yTurn            = !_yTurn;
  return stepsY ? stepY() : stepX();
}

int MouseMotion::stepX() {
  if (_dx > 0) {
    _dx--;
    return X_PLUS;
  }
  _dx++;
  return X_MINUS;
}

int MouseMotion::stepY() {
  if (_dy > 0) {
    _dy--;
    return Y_PLUS;
  }
  _dy++;
  return Y_MINUS;
}

void MouseMotion::move(int dx, int dy) {
  _dx += dx;
  _dy += dy;
}

int MouseMotion::readMouse() {
  if (isDiagonal()) {
    return alternateStep();
  }
  if (_dx != 0) {
    return stepX();
  }
  if (_dy != 0) {
    return stepY();
  }
  return NO_MOTION;
}
