#include "MouseButtonsLayout.hpp"


static const MouseButton LEFT_TO_RIGHT[] = { MouseButton::RED, MouseButton::YELLOW, MouseButton::BLUE };
static const int         BUTTONS         = 3;

MouseButtonsLayout::MouseButtonsLayout(const PageRect& area) :
  _area(area)
{
}

PageRect MouseButtonsLayout::frameOf(MouseButton button) const {
  const double left = _area.minX() + SPACING + columnOf(button) * (buttonWidth() + SPACING);
  return PageRect(left, _area.minY() + SPACING, buttonWidth(), _area.height() - 2 * SPACING);
}

int MouseButtonsLayout::columnOf(MouseButton button) {
  switch (button) {
    case MouseButton::RED:
      return 0;
    case MouseButton::YELLOW:
      return 1;
    case MouseButton::BLUE:
      return 2;
  }
  return 0;
}

double MouseButtonsLayout::buttonWidth() const {
  return (_area.width() - (BUTTONS + 1) * SPACING) / BUTTONS;
}

std::optional<MouseButton> MouseButtonsLayout::buttonAt(const PagePoint& point) const {
  for (const MouseButton button : LEFT_TO_RIGHT) {
    if (frameOf(button).contains(point)) {
      return button;
    }
  }
  return std::nullopt;
}
