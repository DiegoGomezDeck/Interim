#include "AltoKeyTouches.hpp"


AltoKeyTouches::AltoKeyTouches(AltoKeyListener* listener) :
  _listener(listener),
  _held()
{
}

void AltoKeyTouches::began(uintptr_t touch, const PagePoint& point, const AltoKeyboardLayout& layout) {
  const std::optional<AltoKey> key = layout.keyAt(point);
  if (!key.has_value()) {
    return;
  }
  if (!isHeld(*key)) {
    _listener->altoKeyDown(*key);
  }
  _held[touch] = *key;
}

void AltoKeyTouches::ended(uintptr_t touch) {
  const auto held = _held.find(touch);
  if (held == _held.end()) {
    return;
  }
  const AltoKey key = held->second;
  _held.erase(held);
  if (!isHeld(key)) {
    _listener->altoKeyUp(key);
  }
}

bool AltoKeyTouches::isHeld(AltoKey key) const {
  for (const auto& touch : _held) {
    if (touch.second == key) {
      return true;
    }
  }
  return false;
}
