#include "MouseFollower.hpp"


MouseFollower::MouseFollower(const MouseLocation* location, PacedInput* input) :
  _location(location),
  _input(input),
  _isFollowing(false),
  _targetX(0),
  _targetY(0),
  _hasMoved(false),
  _moveFromX(0),
  _moveFromY(0),
  _moveToX(0),
  _moveToY(0),
  _lastX(0),
  _lastY(0),
  _stillFrames(0)
{
}

bool MouseFollower::isAt(int x, int y) const {
  return _location->x() == x && _location->y() == y;
}

void MouseFollower::countStillFrames() {
  _stillFrames = isAt(_lastX, _lastY) ? _stillFrames + 1 : 0;
  _lastX       = _location->x();
  _lastY       = _location->y();
}

bool MouseFollower::isMoveTaken() const {
  return !_hasMoved || isAt(_moveToX, _moveToY) || _stillFrames >= SETTLED_FRAMES;
}

bool MouseFollower::isKeptFromTarget() const {
  return _hasMoved && isAt(_moveFromX, _moveFromY) && _moveToX == _targetX && _moveToY == _targetY;
}

void MouseFollower::moveToTarget() {
  _moveFromX   = _location->x();
  _moveFromY   = _location->y();
  _moveToX     = _targetX;
  _moveToY     = _targetY;
  _hasMoved    = true;
  _stillFrames = 0;
  _input->pacer()->mouseMoved(_moveToX - _moveFromX, _moveToY - _moveFromY);
}

void MouseFollower::follow(int x, int y) {
  _targetX     = x;
  _targetY     = y;
  _isFollowing = true;
}

void MouseFollower::stop() {
  _isFollowing = false;
  _hasMoved    = false;
}

void MouseFollower::step() {
  countStillFrames();
  if (!_isFollowing || !isMoveTaken()) {
    return;
  }
  if (isAt(_targetX, _targetY) || isKeptFromTarget()) {
    stop();
    return;
  }
  moveToTarget();
}
