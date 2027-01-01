#ifndef PanelThicknesses_hpp
#define PanelThicknesses_hpp

#include "panels/Edge.hpp"
#include "panels/PageSize.hpp"


class PanelThicknesses {
private:
  static constexpr double KEYBOARD_PANEL           = 270;
  static constexpr double LOW_KEYBOARD_PANEL       = 200;
  static constexpr double LOWEST_WHOLE_PAGE        = 500;
  static constexpr double KEYSET_PANEL             = 290;
  static constexpr double KEYSET_ROW               = 94;
  static constexpr double KEYBOARD_PANEL_PER_WIDTH = 0.6;
  static constexpr double KEYSET_PANEL_PER_WIDTH   = 0.45;
  static constexpr double NARROWEST_IPAD           = 500;
  static constexpr double RIGHT_PANEL_ON_AN_IPAD   = 0.5;
  static constexpr double LEAST_ON_AN_IPAD         = 360;
  static constexpr double RIGHT_PANEL_ON_AN_IPHONE = 0.9;
  static constexpr double MOST_OF_THE_ROOM         = 0.6;
  static constexpr double SETUP_MARGIN             = 8;

  const PageSize _page;

  bool isLow() const;

  bool isNarrowAndUpright() const;

  double atMost(double thickness, double perWidth) const;

public:
  explicit PanelThicknesses(const PageSize& page);

  double keyboardPanel() const;

  double keysetPanel() const;

  Edge keysetSide() const;

  double rightPanel() const;

  double setupPanel(bool isEntering) const;

  bool rightPanelCoversTheRoom() const;

};


#endif
