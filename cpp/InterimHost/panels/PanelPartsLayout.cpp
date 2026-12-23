#include "PanelPartsLayout.hpp"


PanelPartsLayout::PanelPartsLayout(const PageRect& area, bool infoOpen, bool helpOpen) :
  _area(area),
  _infoOpen(infoOpen),
  _helpOpen(helpOpen)
{
}

double PanelPartsLayout::partsHeight() const {
  return _area.height() - 2 * TITLE_HEIGHT;
}

double PanelPartsLayout::infoHeight() const {
  if (!_infoOpen) {
    return 0;
  }
  return _helpOpen ? _area.height() / PANEL_HEIGHTS_OF_INFO - TITLE_HEIGHT : partsHeight();
}

double PanelPartsLayout::helpHeight() const {
  return _helpOpen ? partsHeight() - infoHeight() : 0;
}

PageRect PanelPartsLayout::strip(double top, double height) const {
  return PageRect(_area.minX(), top, _area.width(), height);
}

PageRect PanelPartsLayout::infoTitleFrame() const {
  return strip(_area.minY(), TITLE_HEIGHT);
}

PageRect PanelPartsLayout::infoFrame() const {
  return strip(infoTitleFrame().maxY(), infoHeight());
}

PageRect PanelPartsLayout::helpTitleFrame() const {
  return strip(infoFrame().maxY(), TITLE_HEIGHT);
}

PageRect PanelPartsLayout::helpFrame() const {
  return strip(helpTitleFrame().maxY(), helpHeight());
}
