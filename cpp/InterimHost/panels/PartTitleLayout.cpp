#include "PartTitleLayout.hpp"

#include "panels/PanelPart.hpp"

#include <algorithm>


PartTitleLayout::PartTitleLayout(double width) :
  _width(width)
{
}

PageRect PartTitleLayout::centred(double left, double side) {
  return PageRect(left, (PanelPart::titleHeight() - side) / 2, side, side);
}

double PartTitleLayout::nameLeft() const {
  return iconFrame().maxX() + GAP;
}

double PartTitleLayout::textsEnd() const {
  return chevronFrame().minX() - GAP;
}

PageRect PartTitleLayout::iconFrame() const {
  return centred(SIDE, ICON);
}

PageRect PartTitleLayout::nameFrame(double nameWidth) const {
  return PageRect(nameLeft(), 0, std::min(nameWidth, textsEnd() - nameLeft()), PanelPart::titleHeight());
}

PageRect PartTitleLayout::detailFrame(double nameWidth) const {
  const double left = nameFrame(nameWidth).maxX() + GAP;
  return PageRect(left, 0, std::max(0.0, textsEnd() - left), PanelPart::titleHeight());
}

PageRect PartTitleLayout::chevronFrame() const {
  return centred(_width - SIDE - CHEVRON, CHEVRON);
}
