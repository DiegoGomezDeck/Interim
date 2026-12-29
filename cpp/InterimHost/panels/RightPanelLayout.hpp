#ifndef RightPanelLayout_hpp
#define RightPanelLayout_hpp

#include "panels/PageRect.hpp"


class RightPanelLayout {
private:
  static constexpr double GRIP        = 18;
  static constexpr double MARGIN      = 8;
  static constexpr double TOP         = 6;
  static constexpr double CLOSE       = 44;
  static constexpr double NAME_GAP    = 4;
  static constexpr double TILE_GAP    = 6;
  static constexpr double TILE_HEIGHT = 56;
  static constexpr double BOTTOM      = 10;
  static constexpr int    MOST_IN_ROW = 5;

  const double _width;
  const int    _tiles;

  double innerWidth() const;

  int rows() const;

  int tilesInTheFirstRow() const;

public:
  RightPanelLayout(double width, int tiles);

  PageRect headerFrame() const;

  PageRect closeFrame() const;

  PageRect nameFrame() const;

  PageRect tileFrame(int tile) const;

  PageRect partsArea(double height) const;

};


#endif
