#include "PanelThicknesses.hpp"

#include <algorithm>


PanelThicknesses::PanelThicknesses(const PageSize& page) :
  _page(page)
{
}

double PanelThicknesses::keyboardPanel() const {
  return atMost(KEYBOARD_PANEL, KEYBOARD_PANEL_PER_WIDTH);
}

double PanelThicknesses::keysetPanel() const {
  return atMost(KEYSET_PANEL, KEYSET_PANEL_PER_WIDTH);
}

double PanelThicknesses::rightPanel() const {
  return atMost(RIGHT_PANEL, RIGHT_PANEL_PER_WIDTH);
}

double PanelThicknesses::atMost(double thickness, double perWidth) const {
  return std::min(thickness, perWidth * _page.width());
}
