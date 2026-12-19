#include "KeysetLayout.hpp"


KeysetLayout::KeysetLayout(const PageRect& area) :
  _row(area, KEYS, SPACING)
{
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
