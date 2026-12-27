#include "PanelPart.hpp"


PanelPart::PanelPart(bool isOpen, double shownHeight) :
  _isOpen(isOpen),
  _shownHeight(shownHeight)
{
}

PanelPart PanelPart::open(double shownHeight) {
  return PanelPart(true, shownHeight);
}

PanelPart PanelPart::folded() {
  return PanelPart(false, 0);
}

double PanelPart::titleHeight() {
  return TITLE_HEIGHT;
}

bool PanelPart::isOpen() const {
  return _isOpen;
}

double PanelPart::shownHeight() const {
  return _shownHeight;
}

double PanelPart::height() const {
  return TITLE_HEIGHT + _shownHeight;
}
