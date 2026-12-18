#include "MouseButtonTouches.hpp"


MouseButtonTouches::MouseButtonTouches(MouseButtonListener* listener) :
  _listener(listener),
  _held()
{
}

void MouseButtonTouches::began(uintptr_t touch, const PagePoint& point, const MouseButtonsLayout& layout) {
  const std::optional<MouseButton> button = layout.buttonAt(point);
  if (!button.has_value()) {
    return;
  }
  if (!isHeld(*button)) {
    _listener->mouseButtonDown(*button);
  }
  _held[touch] = *button;
}

void MouseButtonTouches::ended(uintptr_t touch) {
  const auto held = _held.find(touch);
  if (held == _held.end()) {
    return;
  }
  const MouseButton button = held->second;
  _held.erase(held);
  if (!isHeld(button)) {
    _listener->mouseButtonUp(button);
  }
}

bool MouseButtonTouches::isHeld(MouseButton button) const {
  for (const auto& touch : _held) {
    if (touch.second == button) {
      return true;
    }
  }
  return false;
}
