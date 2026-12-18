#include "KeysetTouches.hpp"


KeysetTouches::KeysetTouches(KeysetListener* listener) :
  _listener(listener),
  _held()
{
}

void KeysetTouches::began(uintptr_t touch, const PagePoint& point, const KeysetLayout& layout) {
  const std::optional<KeysetKey> key = layout.keyAt(point);
  if (!key.has_value()) {
    return;
  }
  if (!isHeld(*key)) {
    _listener->keysetKeyDown(*key);
  }
  _held[touch] = *key;
}

void KeysetTouches::ended(uintptr_t touch) {
  const auto held = _held.find(touch);
  if (held == _held.end()) {
    return;
  }
  const KeysetKey key = held->second;
  _held.erase(held);
  if (!isHeld(key)) {
    _listener->keysetKeyUp(key);
  }
}

bool KeysetTouches::isHeld(KeysetKey key) const {
  for (const auto& touch : _held) {
    if (touch.second == key) {
      return true;
    }
  }
  return false;
}
