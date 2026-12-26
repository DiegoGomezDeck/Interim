#ifndef LobbyCardShape_hpp
#define LobbyCardShape_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class LobbyCardShape {
private:
  static constexpr double LOWEST_THUMBNAIL       = 1.0 / 3.0;
  static constexpr double LYING_THUMBNAIL_WIDTH  = 72;
  static constexpr double LYING_THUMBNAIL_HEIGHT = 96;
  static constexpr double SIDE_PADDING           = 16;
  static constexpr double TOP_PADDING            = 14;
  static constexpr double BOTTOM_PADDING         = 16;
  static constexpr double LYING_SIDE_PADDING     = 12;
  static constexpr double LYING_PADDING          = 10;

  PageSize  _size;
  PageSize  _thumbnail;
  PagePoint _bodyCorner;
  double    _sidePadding;
  double    _topPadding;
  double    _bottomPadding;

  LobbyCardShape(const PageSize& size, const PageSize& thumbnail, const PagePoint& bodyCorner, double sidePadding, double topPadding, double bottomPadding);

  static double altoScreenHeight(double width);

public:
  static LobbyCardShape upright(double width, double bodyHeight);

  static LobbyCardShape lying(double width, double bodyHeight);

  double width() const;

  double height() const;

  PageRect thumbnailFrame() const;

  PagePoint textCorner() const;

  double bodyWidth() const;

  double topPadding() const;

  double bottomPadding() const;

};


#endif
