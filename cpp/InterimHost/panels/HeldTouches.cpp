#include "HeldTouches.hpp"


HeldTouches::HeldTouches() :
  _held()
{
}

void HeldTouches::began(uintptr_t touch, int button, ButtonListener* listener) {
  if (!isHeld(button)) {
    listener->buttonDown(button);
  }
  _held[touch] = button;
}

void HeldTouches::ended(uintptr_t touch, ButtonListener* listener) {
  if (_held.count(touch) == 0) {
    return;
  }
  const int button = _held.at(touch);
  _held.erase(touch);
  if (!isHeld(button)) {
    listener->buttonUp(button);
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
