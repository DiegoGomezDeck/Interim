#include "PanelPartsLayout.hpp"


PanelPartsLayout::PanelPartsLayout(const PageRect& area, bool infoOpen, bool helpOpen, bool usingInterimOpen) :
  _area(area),
  _infoOpen(infoOpen),
  _helpOpen(helpOpen),
  _usingInterimOpen(usingInterimOpen)
{
}

double PanelPartsLayout::partsHeight() const {
  return _area.height() - TITLES * TITLE_HEIGHT;
}

double PanelPartsLayout::infoHeight() const {
  if (!_infoOpen) {
    return 0;
  }
  return _helpOpen || _usingInterimOpen ? _area.height() / PANEL_HEIGHTS_OF_INFO - TITLE_HEIGHT : partsHeight();
}

double PanelPartsLayout::helpsHeight() const {
  const double left = partsHeight() - infoHeight();
  return _helpOpen && _usingInterimOpen ? left / 2 : left;
}

double PanelPartsLayout::helpHeight() const {
  return _helpOpen ? helpsHeight() : 0;
}

double PanelPartsLayout::usingInterimHeight() const {
  return _usingInterimOpen ? helpsHeight() : 0;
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

PageRect PanelPartsLayout::usingInterimTitleFrame() const {
  return strip(helpFrame().maxY(), TITLE_HEIGHT);
}

PageRect PanelPartsLayout::usingInterimFrame() const {
  return strip(usingInterimTitleFrame().maxY(), usingInterimHeight());
}
