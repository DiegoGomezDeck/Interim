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

PageRect RightPanelLayout::leftHalfOf(const PageRect& strip) const {
  return PageRect(strip.minX(), strip.minY(), (strip.width() - SPACING) / 2, strip.height());
}

PageRect RightPanelLayout::rightHalfOf(const PageRect& strip) const {
  const PageRect left = leftHalfOf(strip);
  return PageRect(left.minX() + left.width() + SPACING, left.minY(), left.width(), left.height());
}

PageRect RightPanelLayout::lobbyButtonFrame() const {
  return leftHalfOf(buttonFrame(0));
}

PageRect RightPanelLayout::saveButtonFrame() const {
  return rightHalfOf(buttonFrame(0));
}

PageRect RightPanelLayout::overviewButtonFrame() const {
  return buttonFrame(1);
}

PageRect RightPanelLayout::titleBarsFrame() const {
  return buttonFrame(_buttons);
}

PageRect RightPanelLayout::backgroundFrame() const {
  return leftHalfOf(buttonFrame(_buttons + 1));
}

PageRect RightPanelLayout::borderFrame() const {
  return rightHalfOf(buttonFrame(_buttons + 1));
}

PageRect RightPanelLayout::infoFrame() const {
  const double top = SPACING + (_buttons + 2) * (BUTTON_HEIGHT + SPACING);
  return PageRect(_area.minX() + SPACING, _area.minY() + top, _area.width() - 2 * SPACING, _area.height() - top - SPACING);
}
