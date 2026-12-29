#include "Trackpad.hpp"

#include "SharedConversions.hpp"

#include <cmath>


Trackpad::Trackpad(TrackpadListener* listener) :
  _listener(listener),
  _places(),
  _fingers(0),
  _place(0, 0),
  _beganMillis(0),
  _mayBeTap(false)
{
}

void Trackpad::began(int finger, const PagePoint& place, double millis) {
  if (_places.empty() || !isSoon(millis)) {
    beginGesture(millis);
  }
  _places.erase(finger);
  _places.insert({ finger, place });
  _fingers++;
  _place = place;
}

void Trackpad::beginGesture(double millis) {
  _places.clear();
  _fingers     = 0;
  _beganMillis = millis;
  _mayBeTap    = true;
}

void Trackpad::moved(int finger, const PagePoint& place, double millis) {
  if (!isFollowed(finger) || isTapSoFar(finger, place, millis)) {
    return;
  }
  if (_mayBeTap) {
    _mayBeTap = false;
    _place    = place;
    return;
  }
  if (_fingers == 1) {
    drag(place);
  }
}

void Trackpad::ended(int finger, double millis) {
  if (_places.erase(finger) > 0 && _places.empty() && _mayBeTap && isSoon(millis)) {
    _listener->trackpadTapped(_fingers);
  }
}

void Trackpad::cancelled(int finger) {
  if (_places.erase(finger) > 0) {
    _mayBeTap = false;
  }
}

bool Trackpad::isFollowed(int finger) const {
  return _places.count(finger) > 0;
}

bool Trackpad::isTapSoFar(int finger, const PagePoint& place, double millis) const {
  return _mayBeTap && isSoon(millis) && isWithinReach(finger, place);
}

bool Trackpad::isSoon(double millis) const {
  return millis - _beganMillis <= TAP_MILLIS;
}

bool Trackpad::isWithinReach(int finger, const PagePoint& place) const {
  const PagePoint& began = _places.at(finger);
  return std::hypot(place.x() - began.x(), place.y() - began.y()) < TAP_REACH;
}

void Trackpad::drag(const PagePoint& place) {
  const int dx = SharedConversions::truncated(place.x() - _place.x());
  const int dy = SharedConversions::truncated(place.y() - _place.y());
  if (dx == 0 && dy == 0) {
    return;
  }
  _place = PagePoint(_place.x() + dx, _place.y() + dy);
  _listener->trackpadMoved(dx, dy);
}
