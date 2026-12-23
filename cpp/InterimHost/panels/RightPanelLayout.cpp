#include "RightPanelLayout.hpp"


RightPanelLayout::RightPanelLayout(const PageRect& area) :
  _area(area),
  _buttons(1)
{
}

RightPanelLayout::RightPanelLayout(const PageRect& area, int buttons) :
  _area(area),
  _buttons(buttons)
{
}

RightPanelLayout RightPanelLayout::withOverviewButton(const PageRect& area) {
  return RightPanelLayout(area, 2);
}

PageRect RightPanelLayout::buttonFrame(int button) const {
  return PageRect(_area.minX() + SPACING, _area.minY() + SPACING + button * (BUTTON_HEIGHT + SPACING), _area.width() - 2 * SPACING, BUTTON_HEIGHT);
}

PageRect RightPanelLayout::lobbyButtonFrame() const {
  const PageRect strip = buttonFrame(0);
  return PageRect(strip.minX(), strip.minY(), (strip.width() - SPACING) / 2, strip.height());
}

PageRect RightPanelLayout::saveButtonFrame() const {
  const PageRect lobby = lobbyButtonFrame();
  return PageRect(lobby.minX() + lobby.width() + SPACING, lobby.minY(), lobby.width(), lobby.height());
}

PageRect RightPanelLayout::overviewButtonFrame() const {
  return buttonFrame(1);
}

PageRect RightPanelLayout::infoFrame() const {
  const double top = SPACING + _buttons * (BUTTON_HEIGHT + SPACING);
  return PageRect(_area.minX() + SPACING, _area.minY() + top, _area.width() - 2 * SPACING, _area.height() - top - SPACING);
}

PageRect RightPanelLayout::printerFrame() const {
  return PageRect(_area.minX() + SPACING, _area.minY() + _area.height() - SPACING - PRINTER_HEIGHT, _area.width() - 2 * SPACING, PRINTER_HEIGHT);
}

PageRect RightPanelLayout::infoFrameAbovePrinter() const {
  const PageRect info = infoFrame();
  return PageRect(info.minX(), info.minY(), info.width(), info.height() - PRINTER_HEIGHT - SPACING);
}
