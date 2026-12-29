#ifndef LobbyCardShape_hpp
#define LobbyCardShape_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class LobbyCardShape {
private:
  static constexpr double LOWEST_UNCOVERED     = 1.0 / 3.0;
  static constexpr double PANEL_BLUR           = 0.005;
  static constexpr double SIDE_PADDING         = 16;
  static constexpr double TOP_PADDING          = 14;
  static constexpr double BOTTOM_PADDING       = 16;
  static constexpr double SMALL_SIDE_PADDING   = 11;
  static constexpr double SMALL_TOP_PADDING    = 9;
  static constexpr double SMALL_BOTTOM_PADDING = 11;

  PageSize _size;
  PageRect _panel;
  double   _sidePadding;
  double   _topPadding;
  double   _bottomPadding;
  bool     _showsDescription;

  LobbyCardShape(double width, double bodyHeight, double sidePadding, double topPadding, double bottomPadding, bool showsDescription);

  static double altoScreenHeight(double width);

  static double uncoveredHeight(double width, double bodyHeight);

public:
  static LobbyCardShape large(double width, double bodyHeight);

  static LobbyCardShape small(double width, double bodyHeight);

  bool showsDescription() const;

  double width() const;

  double height() const;

  PageRect thumbnailFrame() const;

  PageRect uncoveredThumbnailFrame() const;

  PageSize thumbnailOf(const PageSize& screenshot) const;

  PageRect panelFrame() const;

  double panelBlur() const;

  PagePoint textCorner() const;

  double bodyWidth() const;

  double topPadding() const;

  double bottomPadding() const;

};


#endif
