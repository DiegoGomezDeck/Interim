#include "KeysetLayout.hpp"


KeysetLayout::KeysetLayout(const PageRect& area) :
  _area(area),
  _row(isWide(area) ? besideTheCloseButton(area) : underTheCloseButton(area), KEYS, SPACING)
{
}

bool KeysetLayout::isWide(const PageRect& area) {
  return area.width() > WIDE_FOR_ITS_KEYS * area.height();
}

PageRect KeysetLayout::besideTheCloseButton(const PageRect& area) {
  const double taken = SPACING + CLOSE_SIZE;
  return PageRect(area.minX() + taken, area.minY(), area.width() - taken, area.height());
}

PageRect KeysetLayout::underTheCloseButton(const PageRect& area) {
  const double taken = SPACING + CLOSE_SIZE;
  return PageRect(area.minX(), area.minY() + taken, area.width(), area.height() - taken);
}

PageRect KeysetLayout::closeFrame() const {
  const double top = isWide(_area) ? (_area.height() - CLOSE_SIZE) / 2 : SPACING;
  return PageRect(_area.minX() + SPACING, _area.minY() + top, CLOSE_SIZE, CLOSE_SIZE);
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
