#include "MouseEventButtons.hpp"


bool MouseEventButtons::isMouseButton(int button) {
  return button == MAIN || button == AUXILIARY || button == SECONDARY;
}

MouseButton MouseEventButtons::mouseButton(int button) {
  if (button == AUXILIARY) {
    return MouseButton::YELLOW;
  }
  if (button == SECONDARY) {
    return MouseButton::BLUE;
  }
  return MouseButton::RED;
}
