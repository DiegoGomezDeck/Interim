#include "KeyboardPanelLayout.hpp"

#include "AltoKeyboardLayout.hpp"


KeyboardPanelLayout::KeyboardPanelLayout(const PageRect& area) :
  _area(area)
{
}

PageRect KeyboardPanelLayout::keysArea() const {
  return PageRect(_area.minX(), _area.minY() + ROW_HEIGHT, _area.width(), _area.height() - ROW_HEIGHT);
}

PageRect KeyboardPanelLayout::pasteFrame() const {
  return PageRect(_area.minX() + SPACING, _area.minY() + SPACING, PASTE_COLUMNS * keyWidth() - SPACING, ROW_HEIGHT - 2 * SPACING);
}

PageRect KeyboardPanelLayout::mouseButtonsArea() const {
  const double left = MOUSE_COLUMN * keyWidth();
  return PageRect(_area.minX() + left, _area.minY(), _area.width() - left, ROW_HEIGHT);
}

double KeyboardPanelLayout::keyWidth() const {
  return AltoKeyboardLayout(keysArea()).keyWidth();
}
