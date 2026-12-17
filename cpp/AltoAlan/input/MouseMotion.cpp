#include "MouseMotion.hpp"


MouseMotion::MouseMotion() :
  _moves(),
  _currentMove(),
  _yTurn(false),
  _pollCounter(0)
{
}

void MouseMotion::startNextMove() {
  _currentMove.start(_moves.firstDX(), _moves.firstDY());
  _moves.removeFirst();
}

bool MouseMotion::isStepDue() const {
  return _pollCounter % _currentMove.pollRate() == 0;
}

int MouseMotion::alternateStep() {
  const bool stepsY = _yTurn;
  _yTurn            = !_yTurn;
  return stepsY ? _currentMove.stepY() : _currentMove.stepX();
}

int MouseMotion::step() {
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

void MouseMotion::move(int dx, int dy) {
  _moves.add(dx, dy);
}

int MouseMotion::readMouse() {
  if (_currentMove.isDone() && !_moves.isEmpty()) {
    startNextMove();
  }
  const int bits = isStepDue() ? step() : NO_MOTION;
  _pollCounter++;
  return bits;
}
