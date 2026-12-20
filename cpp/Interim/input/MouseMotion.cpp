#include "MouseMotion.hpp"


MouseMotion::MouseMotion() :
  _moves(),
  _currentMove(),
  _hasCurrentMove(false),
  _yTurn(false),
  _pollCounter(0)
{
}

void MouseMotion::startNextMove() {
  _currentMove.start(_moves.firstDX(), _moves.firstDY());
  _moves.removeFirst();
  _hasCurrentMove = true;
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

int MouseMotion::stepCurrentMove() {
  const int bits  = step();
  _hasCurrentMove = !_currentMove.isDone();
  return bits;
}

int MouseMotion::readMouse() {
  if (!_hasCurrentMove && !_moves.isEmpty()) {
    startNextMove();
  }
  const int bits = _hasCurrentMove && isStepDue() ? stepCurrentMove() : NO_MOTION;
  _pollCounter++;
  return bits;
}

void MouseMotion::saveTo(SnapshotWriter* writer) const {
  _moves.saveTo(writer);
  _currentMove.saveTo(writer);
  writer->writeBool(_hasCurrentMove);
  writer->writeBool(_yTurn);
  writer->writeInt(_pollCounter);
}

void MouseMotion::restoreFrom(SnapshotReader* reader) {
  _moves.restoreFrom(reader);
  _currentMove.restoreFrom(reader);
  _hasCurrentMove = reader->readBool();
  _yTurn          = reader->readBool();
  _pollCounter    = reader->readInt();
}
