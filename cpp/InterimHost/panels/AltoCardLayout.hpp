#ifndef AltoCardLayout_hpp
#define AltoCardLayout_hpp

#include "panels/PageRect.hpp"


class AltoCardLayout {
private:
  static constexpr double WIDTH       = 393;
  static constexpr double INSETS      = 8;
  static constexpr double MARGIN      = 8;
  static constexpr double TOP         = 6;
  static constexpr double CLOSE       = 44;
  static constexpr double NAME_GAP    = 4;
  static constexpr double NAME_HEIGHT = 22;
  static constexpr double TILE_GAP    = 6;
  static constexpr double TILE_HEIGHT = 56;
  static constexpr double BOTTOM      = 10;

  const double _width;
  const double _statusHeight;
  const int    _tiles;

  double textsHeight() const;

  double partsTop() const;

public:
  static double widthIn(double pageWidth);

  AltoCardLayout(double width, double statusHeight, int tiles);

  double heightWith(double partsHeight, double available) const;

  PageRect headerFrame() const;

  PageRect closeFrame() const;

  PageRect nameFrame() const;

  PageRect statusFrame() const;

  PageRect tileFrame(int tile) const;

  PageRect partsFrame(double height) const;

};


#endif
