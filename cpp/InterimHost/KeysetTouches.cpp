#include "KeysetTouches.hpp"


KeysetTouches::KeysetTouches(KeysetListener* listener) :
  _listener(listener),
  _held(this)
{
}

void KeysetTouches::began(uintptr_t touch, const PagePoint& point, const KeysetLayout& layout) {
  const std::optional<KeysetKey> key = layout.keyAt(point);
  if (key.has_value()) {
    _held.began(touch, (int) *key);
  }
}

void KeysetTouches::ended(uintptr_t touch) {
  _held.ended(touch);
}

bool KeysetTouches::isHeld(KeysetKey key) const {
  return _held.isHeld((int) key);
}

void KeysetTouches::buttonDown(int button) {
  _listener->keysetKeyDown((KeysetKey) button);
}

void KeysetTouches::buttonUp(int button) {
  _listener->keysetKeyUp((KeysetKey) button);
}
