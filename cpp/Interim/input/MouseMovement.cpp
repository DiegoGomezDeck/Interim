#include "MouseMovement.hpp"


MouseMovement::MouseMovement() :
  _xSteps(0),
  _ySteps(0),
  _dx(0),
  _dy(0),
  _pollRate(1)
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

bool MouseMovement::isPollRateWithin(int pollRate, int squaredDistance) {
  const int stepPolls     = MOVES_PER_SECOND * pollRate;
  const int distancePolls = POLLS_PER_SECOND - stepPolls;
  return distancePolls >= 0 && squaredDistance <= distancePolls * distancePolls / (stepPolls * stepPolls);
}

int MouseMovement::pollRateFor(int xSteps, int ySteps) {
  if (xSteps >= MOVE_POLLS || ySteps >= MOVE_POLLS) {
    return 1;
  }
  const int squaredDistance = xSteps * xSteps + ySteps * ySteps;
  int       pollRate        = 1;
  while (isPollRateWithin(pollRate + 1, squaredDistance)) {
    pollRate++;
  }
  return pollRate;
}

void MouseMovement::start(int dx, int dy) {
  _xSteps   = magnitude(dx);
  _ySteps   = magnitude(dy);
  _dx       = sign(dx);
  _dy       = sign(dy);
  _pollRate = pollRateFor(_xSteps, _ySteps);
}

int MouseMovement::pollRate() const {
  return _pollRate;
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

void MouseMovement::saveTo(SnapshotWriter* writer) const {
  writer->writeInt(_xSteps);
  writer->writeInt(_ySteps);
  writer->writeInt(_dx);
  writer->writeInt(_dy);
  writer->writeInt(_pollRate);
}

void MouseMovement::restoreFrom(SnapshotReader* reader) {
  _xSteps   = reader->readInt();
  _ySteps   = reader->readInt();
  _dx       = reader->readInt();
  _dy       = reader->readInt();
  _pollRate = reader->readInt();
}
