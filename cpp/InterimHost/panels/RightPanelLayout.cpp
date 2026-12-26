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

RightPanelLayout RightPanelLayout::withStoryButton() const {
  return RightPanelLayout(_area, _buttons + 1);
}

PageRect RightPanelLayout::buttonFrame(int button) const {
  return PageRect(_area.minX() + SPACING, _area.minY() + SPACING + button * (BUTTON_HEIGHT + SPACING), _area.width() - 2 * SPACING, BUTTON_HEIGHT);
}

PageRect RightPanelLayout::besideTheCloseButton() const {
  const PageRect strip = buttonFrame(0);
  const double   taken = CLOSE_WIDTH + SPACING;
  return PageRect(strip.minX() + taken, strip.minY(), strip.width() - taken, strip.height());
}

PageRect RightPanelLayout::leftHalfOf(const PageRect& strip) const {
  return PageRect(strip.minX(), strip.minY(), (strip.width() - SPACING) / 2, strip.height());
}

PageRect RightPanelLayout::rightHalfOf(const PageRect& strip) const {
  const PageRect left = leftHalfOf(strip);
  return PageRect(left.minX() + left.width() + SPACING, left.minY(), left.width(), left.height());
}

PageRect RightPanelLayout::closeButtonFrame() const {
  return PageRect(buttonFrame(0).minX(), buttonFrame(0).minY(), CLOSE_WIDTH, BUTTON_HEIGHT);
}

PageRect RightPanelLayout::lobbyButtonFrame() const {
  return leftHalfOf(besideTheCloseButton());
}

PageRect RightPanelLayout::saveButtonFrame() const {
  return rightHalfOf(besideTheCloseButton());
}

PageRect RightPanelLayout::overviewButtonFrame() const {
  return buttonFrame(1);
}

PageRect RightPanelLayout::storyButtonFrame() const {
  return buttonFrame(_buttons - 1);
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
