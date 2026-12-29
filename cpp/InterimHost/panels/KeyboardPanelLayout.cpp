#include "KeyboardPanelLayout.hpp"

#include "panels/AltoKeyboardLayout.hpp"


KeyboardPanelLayout::KeyboardPanelLayout(const PageRect& area) :
  _area(area)
{
}

bool KeyboardPanelLayout::hasRoomForDetails() const {
  return _area.width() > NARROW;
}

PageRect KeyboardPanelLayout::keysArea() const {
  return PageRect(_area.minX(), _area.minY() + rowHeight(), _area.width(), _area.height() - rowHeight());
}

PageRect KeyboardPanelLayout::closeFrame() const {
  return buttonFrame(0, CLOSE_COLUMNS);
}

PageRect KeyboardPanelLayout::pasteFrame() const {
  return buttonFrame(PASTE_COLUMN, BUTTON_COLUMNS);
}

PageRect KeyboardPanelLayout::commandFrame() const {
  return buttonFrame(COMMAND_COLUMN, BUTTON_COLUMNS);
}

PageRect KeyboardPanelLayout::buttonFrame(double column, double columns) const {
  return PageRect(_area.minX() + column * keyWidth() + SPACING, _area.minY() + SPACING, columns * keyWidth() - SPACING, rowHeight() - 2 * SPACING);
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
