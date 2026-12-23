#ifndef LobbyCardShape_hpp
#define LobbyCardShape_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class LobbyCardShape {
private:
  static constexpr double THUMBNAIL_PROPORTION   = 3.0 / 4.0;
  static constexpr double LYING_THUMBNAIL_WIDTH  = 72;
  static constexpr double LYING_THUMBNAIL_HEIGHT = 96;
  static constexpr double SIDE_PADDING           = 16;
  static constexpr double TOP_PADDING            = 14;
  static constexpr double BOTTOM_PADDING         = 16;
  static constexpr double LYING_SIDE_PADDING     = 12;
  static constexpr double LYING_PADDING          = 10;

  double    _width;
  PageSize  _thumbnail;
  PagePoint _textCorner;
  double    _sidePadding;
  double    _bottomPadding;

  LobbyCardShape(double width, const PageSize& thumbnail, const PagePoint& textCorner, double sidePadding, double bottomPadding);

public:
  static LobbyCardShape upright(double width);

  static LobbyCardShape lying(double width);

  double width() const;

  PageRect thumbnailFrame() const;

  PagePoint textCorner() const;

  double bodyWidth() const;

  double bottomPadding() const;

};


#endif
