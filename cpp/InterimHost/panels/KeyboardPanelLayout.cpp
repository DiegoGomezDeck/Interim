#include "KeyboardPanelLayout.hpp"

#include "panels/AltoKeyboardLayout.hpp"


KeyboardPanelLayout::KeyboardPanelLayout(const PageRect& area) :
  _area(area)
{
}

PageRect KeyboardPanelLayout::keysArea() const {
  return PageRect(_area.minX(), _area.minY() + rowHeight(), _area.width(), _area.height() - rowHeight());
}

PageRect KeyboardPanelLayout::pasteFrame() const {
  return buttonFrame(0);
}

PageRect KeyboardPanelLayout::commandFrame() const {
  return buttonFrame(COMMAND_COLUMN);
}

PageRect KeyboardPanelLayout::buttonFrame(double column) const {
  return PageRect(_area.minX() + column * keyWidth() + SPACING, _area.minY() + SPACING, BUTTON_COLUMNS * keyWidth() - SPACING, rowHeight() - 2 * SPACING);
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
