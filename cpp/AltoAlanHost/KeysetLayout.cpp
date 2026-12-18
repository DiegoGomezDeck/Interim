#include "KeysetLayout.hpp"


KeysetLayout::KeysetLayout(const PageRect& area) :
  _area(area)
{
}

PageRect KeysetLayout::frameOf(KeysetKey key) const {
  const double left = _area.minX() + SPACING + (int) key * (keyWidth() + SPACING);
  return PageRect(left, _area.minY() + SPACING, keyWidth(), _area.height() - 2 * SPACING);
}

double KeysetLayout::keyWidth() const {
  return (_area.width() - (KEYS + 1) * SPACING) / KEYS;
}

std::optional<KeysetKey> KeysetLayout::keyAt(const PagePoint& point) const {
  for (int key = 0; key < KEYS; key++) {
    if (frameOf((KeysetKey) key).contains(point)) {
      return (KeysetKey) key;
    }
  }
  return std::nullopt;
}
