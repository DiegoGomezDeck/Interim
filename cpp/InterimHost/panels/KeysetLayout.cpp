#include "KeysetLayout.hpp"


KeysetLayout::KeysetLayout(const PageRect& area) :
  _area(area),
  _row(underTheCloseButton(area), KEYS, SPACING)
{
}

PageRect KeysetLayout::underTheCloseButton(const PageRect& area) {
  const double taken = SPACING + CLOSE_SIZE;
  return PageRect(area.minX(), area.minY() + taken, area.width(), area.height() - taken);
}

PageRect KeysetLayout::closeFrame() const {
  return PageRect(_area.minX() + SPACING, _area.minY() + SPACING, CLOSE_SIZE, CLOSE_SIZE);
}

PageRect KeysetLayout::frameOf(KeysetKey key) const {
  return _row.frameOf((int) key);
}

std::optional<KeysetKey> KeysetLayout::keyAt(const PagePoint& point) const {
  const std::optional<int> column = _row.columnAt(point);
  if (!column.has_value()) {
    return std::nullopt;
  }
  return (KeysetKey) *column;
}
