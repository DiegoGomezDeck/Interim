#include "MouseButtonsLayout.hpp"


static const MouseButton LEFT_TO_RIGHT[] = { MouseButton::RED, MouseButton::YELLOW, MouseButton::BLUE };
static const int         BUTTONS         = 3;

MouseButtonsLayout::MouseButtonsLayout(const PageRect& area) :
  _row(area, BUTTONS, SPACING)
{
}

PageRect MouseButtonsLayout::frameOf(MouseButton button) const {
  return _row.frameOf(columnOf(button));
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

std::optional<MouseButton> MouseButtonsLayout::buttonAt(const PagePoint& point) const {
  const std::optional<int> column = _row.columnAt(point);
  if (!column.has_value()) {
    return std::nullopt;
  }
  return LEFT_TO_RIGHT[*column];
}
