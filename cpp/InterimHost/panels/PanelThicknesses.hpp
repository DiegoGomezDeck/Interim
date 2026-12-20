#ifndef PanelThicknesses_hpp
#define PanelThicknesses_hpp

#include "panels/PageSize.hpp"


class PanelThicknesses {
private:
  static constexpr double KEYBOARD_PANEL           = 280;
  static constexpr double KEYSET_PANEL             = 300;
  static constexpr double RIGHT_PANEL              = 360;
  static constexpr double KEYBOARD_PANEL_PER_WIDTH = 0.6;
  static constexpr double KEYSET_PANEL_PER_WIDTH   = 0.45;
  static constexpr double RIGHT_PANEL_PER_WIDTH    = 0.9;

  const PageSize _page;

  double atMost(double thickness, double perWidth) const;

public:
  explicit PanelThicknesses(const PageSize& page);

  double keyboardPanel() const;

  double keysetPanel() const;

  double rightPanel() const;

};


#endif
