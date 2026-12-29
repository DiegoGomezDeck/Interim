#include "MouseEventButtons.hpp"


MouseEventButtons::MouseEventButtons() {
  for (int button = 0; button < BUTTONS; button++) {
    _pressed[button] = usualMouseButton(button);
  }
}

bool MouseEventButtons::isMouseButton(int button) {
  return button == MAIN || button == AUXILIARY || button == SECONDARY;
}

MouseButton MouseEventButtons::usualMouseButton(int button) {
  if (button == AUXILIARY) {
    return MouseButton::YELLOW;
  }
  if (button == SECONDARY) {
    return MouseButton::BLUE;
  }
  return MouseButton::RED;
}

MouseButton MouseEventButtons::chosenMouseButton(int button, bool optionKey) {
  if (button == MAIN && optionKey) {
    return MouseButton::YELLOW;
  }
  return usualMouseButton(button);
}

MouseButton MouseEventButtons::press(int button, bool optionKey) {
  _pressed[button] = chosenMouseButton(button, optionKey);
  return _pressed[button];
}

MouseButton MouseEventButtons::release(int button) {
  const MouseButton released = _pressed[button];
  _pressed[button]           = usualMouseButton(button);
  return released;
}
