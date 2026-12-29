#ifndef RightPanelLayout_hpp
#define RightPanelLayout_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class RightPanelLayout {
private:
  static constexpr double GRIP            = 18;
  static constexpr double MARGIN          = 8;
  static constexpr double TOP             = 6;
  static constexpr double CLOSE           = 44;
  static constexpr double NAME_GAP        = 4;
  static constexpr double TILE_GAP        = 6;
  static constexpr double TILE_HEIGHT     = 56;
  static constexpr double LOW_PANEL       = 500;
  static constexpr double LOW_TILE_HEIGHT = 44;
  static constexpr double BOTTOM          = 10;
  static constexpr int    MOST_IN_ROW     = 5;

  const PageSize _panel;
  const int      _tiles;
  const double   _buttonReach;

  double innerWidth() const;

  double tileHeight() const;

  int rows() const;

  int tilesInTheFirstRow() const;

public:
  RightPanelLayout(const PageSize& panel, int tiles, double buttonReach);

  PageRect headerFrame() const;

  PageRect closeFrame() const;

  PageRect nameFrame() const;

  PageRect tileFrame(int tile) const;

  PageRect scrollFrame() const;

  PageRect partsArea() const;

  bool hasPlaceForTheButton() const;

};


#endif
