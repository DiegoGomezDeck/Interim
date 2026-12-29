#ifndef TrackpadPageLayout_hpp
#define TrackpadPageLayout_hpp

#include "panels/PageRect.hpp"


class TrackpadPageLayout {
private:
  static constexpr double MARGIN       = 12;
  static constexpr double GAP          = 8;
  static constexpr double SPACING      = 4;
  static constexpr double ROW_HEIGHT   = 68;
  static constexpr double PANEL_BUTTON = 44;

  const PageRect _page;
  const bool     _hasMouseButtons;

  double rowTop() const;

  double trackpadBottom() const;

public:
  static constexpr double ALTO_POINTS_PER_POINT = 1.5;

  TrackpadPageLayout(const PageRect& page, bool hasMouseButtons);

  PageRect trackpadFrame() const;

  PageRect mouseButtonsFrame() const;

  PageRect panelButtonFrame() const;

};


#endif
