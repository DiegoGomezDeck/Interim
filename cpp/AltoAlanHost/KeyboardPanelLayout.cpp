#include "KeyboardPanelLayout.hpp"

#include "AltoKeyboardLayout.hpp"


KeyboardPanelLayout::KeyboardPanelLayout(const PageRect& area) :
  _area(area)
{
}

PageRect KeyboardPanelLayout::keysArea() const {
  return PageRect(_area.minX(), _area.minY() + rowHeight(), _area.width(), _area.height() - rowHeight());
}

PageRect KeyboardPanelLayout::pasteFrame() const {
  return PageRect(_area.minX() + SPACING, _area.minY() + SPACING, PASTE_COLUMNS * keyWidth() - SPACING, rowHeight() - 2 * SPACING);
}

PageRect KeyboardPanelLayout::mouseButtonsArea() const {
  const double left = MOUSE_COLUMN * keyWidth();
  return PageRect(_area.minX() + left, _area.minY(), _area.width() - left, rowHeight());
}

double KeyboardPanelLayout::rowHeight() const {
  return ROW_SHARE * _area.height();
}

double KeyboardPanelLayout::keyWidth() const {
  return AltoKeyboardLayout(keysArea()).keyWidth();
}
