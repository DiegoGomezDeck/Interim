#include "MouseButtonTouches.hpp"


MouseButtonTouches::MouseButtonTouches(MouseButtonListener* listener) :
  _listener(listener),
  _held()
{
}

void MouseButtonTouches::began(uintptr_t touch, const PagePoint& point, const MouseButtonsLayout& layout) {
  const std::optional<MouseButton> button = layout.buttonAt(point);
  if (button.has_value()) {
    _held.began(touch, (int) *button, this);
  }
}

void MouseButtonTouches::ended(uintptr_t touch) {
  _held.ended(touch, this);
}

bool MouseButtonTouches::isHeld(MouseButton button) const {
  return _held.isHeld((int) button);
}

void MouseButtonTouches::buttonDown(int button) {
  _listener->mouseButtonDown((MouseButton) button);
}

void MouseButtonTouches::buttonUp(int button) {
  _listener->mouseButtonUp((MouseButton) button);
}
