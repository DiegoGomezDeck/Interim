#include "HeldTouches.hpp"


HeldTouches::HeldTouches(ButtonListener* listener) :
  _listener(listener),
  _held()
{
}

void HeldTouches::began(uintptr_t touch, int button) {
  if (!isHeld(button)) {
    _listener->buttonDown(button);
  }
  _held[touch] = button;
}

void HeldTouches::ended(uintptr_t touch) {
  const auto held = _held.find(touch);
  if (held == _held.end()) {
    return;
  }
  const int button = held->second;
  _held.erase(held);
  if (!isHeld(button)) {
    _listener->buttonUp(button);
  }
}

bool HeldTouches::isHeld(int button) const {
  for (const auto& touch : _held) {
    if (touch.second == button) {
      return true;
    }
  }
  return false;
}
