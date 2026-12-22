#include "Trackpad.hpp"

#include <cmath>


Trackpad::Trackpad(TrackpadListener* listener) :
  _listener(listener),
  _finger(),
  _place(0, 0),
  _beganMillis(0),
  _mayBeTap(false)
{
}

void Trackpad::began(int finger, const PagePoint& place, double millis) {
  _finger      = finger;
  _place       = place;
  _beganMillis = millis;
  _mayBeTap    = true;
}

void Trackpad::moved(int finger, const PagePoint& place, double millis) {
  if (_finger != finger || isTapSoFar(place, millis)) {
    return;
  }
  if (_mayBeTap) {
    _mayBeTap = false;
    _place    = place;
    return;
  }
  drag(place);
}

void Trackpad::ended(int finger, double millis) {
  if (_finger != finger) {
    return;
  }
  _finger.reset();
  if (_mayBeTap && isSoon(millis)) {
    _listener->trackpadTapped();
  }
}

void Trackpad::cancelled(int finger) {
  if (_finger == finger) {
    _finger.reset();
  }
}

bool Trackpad::isTapSoFar(const PagePoint& place, double millis) const {
  return _mayBeTap && isSoon(millis) && isWithinReach(place);
}

bool Trackpad::isSoon(double millis) const {
  return millis - _beganMillis <= TAP_MILLIS;
}

bool Trackpad::isWithinReach(const PagePoint& place) const {
  return std::hypot(place.x() - _place.x(), place.y() - _place.y()) < TAP_REACH;
}

void Trackpad::drag(const PagePoint& place) {
  const int dx = (int) (place.x() - _place.x());
  const int dy = (int) (place.y() - _place.y());
  if (dx == 0 && dy == 0) {
    return;
  }
  _place = PagePoint(_place.x() + dx, _place.y() + dy);
  _listener->trackpadMoved(dx, dy);
}
