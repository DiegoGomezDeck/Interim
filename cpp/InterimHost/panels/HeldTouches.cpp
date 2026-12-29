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
  if (_held.count(touch) == 0) {
    return;
  }
  const int button = _held.at(touch);
  _held.erase(touch);
  if (!isHeld(button)) {
    _listener->buttonUp(button);
  }
}

bool HeldTouches::isHeld(int button) const {
  for (const auto& [touch, heldButton] : _held) {
    if (heldButton == button) {
      return true;
    }
  }
  return false;
}
