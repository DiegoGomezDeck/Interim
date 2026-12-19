#include "ButtonRowLayout.hpp"


ButtonRowLayout::ButtonRowLayout(const PageRect& area, int buttons, double spacing) :
  _area(area),
  _buttons(buttons),
  _spacing(spacing)
{
}

PageRect ButtonRowLayout::frameOf(int column) const {
  const double left = _area.minX() + _spacing + column * (buttonWidth() + _spacing);
  return PageRect(left, _area.minY() + _spacing, buttonWidth(), _area.height() - 2 * _spacing);
}

double ButtonRowLayout::buttonWidth() const {
  return (_area.width() - (_buttons + 1) * _spacing) / _buttons;
}

std::optional<int> ButtonRowLayout::columnAt(const PagePoint& point) const {
  for (int column = 0; column < _buttons; column++) {
    if (frameOf(column).contains(point)) {
      return column;
    }
  }
  return std::nullopt;
}
