#include "PanelThicknesses.hpp"

#include "panels/EdgePanels.hpp"

#include <algorithm>


PanelThicknesses::PanelThicknesses(const PageSize& page) :
  _page(page)
{
}

double PanelThicknesses::keyboardPanel() const {
  return atMost(isLow() ? LOW_KEYBOARD_PANEL : KEYBOARD_PANEL, KEYBOARD_PANEL_PER_WIDTH);
}

bool PanelThicknesses::isLow() const {
  return _page.height() < LOWEST_WHOLE_PAGE;
}

double PanelThicknesses::keysetPanel() const {
  return keysetSide() == Edge::BOTTOM ? KEYSET_ROW : atMost(KEYSET_PANEL, KEYSET_PANEL_PER_WIDTH);
}

Edge PanelThicknesses::keysetSide() const {
  return isNarrowAndUpright() ? Edge::BOTTOM : Edge::LEFT;
}

bool PanelThicknesses::isNarrowAndUpright() const {
  return _page.width() < NARROWEST_IPAD && _page.height() > _page.width();
}

double PanelThicknesses::rightPanel() const {
  const double shortSide = std::min(_page.width(), _page.height());
  return shortSide < NARROWEST_IPAD ? RIGHT_PANEL_ON_AN_IPHONE * shortSide : std::max(LEAST_ON_AN_IPAD, RIGHT_PANEL_ON_AN_IPAD * shortSide);
}

double PanelThicknesses::setupPanel(bool isEntering) const {
  return isEntering && rightPanelCoversTheRoom() ? _page.width() + EdgePanels::OVERLAY_GRIP - SETUP_MARGIN : rightPanel();
}

bool PanelThicknesses::rightPanelCoversTheRoom() const {
  return rightPanel() > MOST_OF_THE_ROOM * _page.width();
}

double PanelThicknesses::atMost(double thickness, double perWidth) const {
  return std::min(thickness, perWidth * _page.width());
}
