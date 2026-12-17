#include "MouseMotion.hpp"


MouseMotion::MouseMotion() :
  _moves(),
  _currentMove(),
  _yTurn(false)
{
}

void MouseMotion::startNextMove() {
  _currentMove.start(_moves.firstDX(), _moves.firstDY());
  _moves.removeFirst();
}

int MouseMotion::alternateStep() {
  const bool stepsY = _yTurn;
  _yTurn            = !_yTurn;
  return stepsY ? _currentMove.stepY() : _currentMove.stepX();
}

void MouseMotion::move(int dx, int dy) {
  _moves.add(dx, dy);
}

int MouseMotion::readMouse() {
  if (_currentMove.isDone() && !_moves.isEmpty()) {
    startNextMove();
  }
  if (_currentMove.isDiagonal()) {
    return alternateStep();
  }
  if (_currentMove.movesX()) {
    return _currentMove.stepX();
  }
  if (_currentMove.movesY()) {
    return _currentMove.stepY();
  }
  return NO_MOTION;
}
