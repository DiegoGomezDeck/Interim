#include "AltoKeyTouches.hpp"


AltoKeyTouches::AltoKeyTouches(AltoKeyListener* listener) :
  _listener(listener),
  _held()
{
}

void AltoKeyTouches::began(uintptr_t touch, const PagePoint& point, const AltoKeyboardLayout& layout) {
  const std::vector<AltoKey> keys = layout.keysAt(point);
  if (keys.empty()) {
    return;
  }
  for (const AltoKey key : keys) {
    if (!isHeld(key)) {
      _listener->altoKeyDown(key);
    }
  }
  _held[touch] = keys;
}

void AltoKeyTouches::ended(uintptr_t touch) {
  const auto held = _held.find(touch);
  if (held == _held.end()) {
    return;
  }
  const std::vector<AltoKey> keys = held->second;
  _held.erase(held);
  for (auto key = keys.rbegin(); key != keys.rend(); key++) {
    if (!isHeld(*key)) {
      _listener->altoKeyUp(*key);
    }
  }
}

bool AltoKeyTouches::isHeld(AltoKey key) const {
  for (const auto& touch : _held) {
    for (const AltoKey held : touch.second) {
      if (held == key) {
        return true;
      }
    }
  }
  return false;
}

bool AltoKeyTouches::isAbortHeld() const {
  for (const AltoKey key : AltoKeyboardLayout::abortChord()) {
    if (!isHeld(key)) {
      return false;
    }
  }
  return true;
}
