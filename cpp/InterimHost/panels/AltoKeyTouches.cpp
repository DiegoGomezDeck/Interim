#include "AltoKeyTouches.hpp"

#include "SharedConversions.hpp"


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
  if (_held.count(touch) == 0) {
    return;
  }
  const std::vector<AltoKey> keys = _held.at(touch);
  _held.erase(touch);
  for (int index = SharedConversions::toInt(keys.size()) - 1; index >= 0; index--) {
    const AltoKey key = keys[SharedConversions::toIndex(index)];
    if (!isHeld(key)) {
      _listener->altoKeyUp(key);
    }
  }
}

bool AltoKeyTouches::isHeld(AltoKey key) const {
  for (const auto& [touch, keys] : _held) {
    for (const AltoKey held : keys) {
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
