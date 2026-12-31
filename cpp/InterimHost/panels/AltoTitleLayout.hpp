#ifndef AltoTitleLayout_hpp
#define AltoTitleLayout_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class AltoTitleLayout {
private:
  static constexpr int    MOST_BARS              = 40;
  static constexpr double LONGEST_THUMBNAIL      = 150;
  static constexpr double LONGEST_WITH_NO_SPEED  = 220;
  static constexpr double LONGEST_WITH_TWO_LINES = 350;
  static constexpr double PADDING                = 10;
  static constexpr double THUMBNAIL_PADDING      = 4;
  static constexpr double SPEED_MARGIN           = 5;
  static constexpr double SPEED_PADDING          = 8;
  static constexpr double BAR_WIDTH              = 2;
  static constexpr double BAR_GAP                = 1;
  static constexpr double BARS_HEIGHT            = 14;
  static constexpr double FIGURE_GAP             = 6;
  static constexpr double FIGURE_LENGTH          = 35;
  static constexpr double ICON_LENGTH            = 44;
  static constexpr double CARD_ICON_LENGTH       = 20;

  const PageSize _title;
  const double   _nameLength;
  const bool     _hasBothArrows;

  double padding() const;

  double iconsLength() const;

  double speedHeight() const;

  double barsLength() const;

  double speedLength() const;

public:
  AltoTitleLayout(const PageSize& title, double nameLength);

  AltoTitleLayout(const PageSize& title, double nameLength, bool hasBothArrows);

  bool showsTheIcons() const;

  bool showsTheSpeed() const;

  int bars() const;

  PageRect nameFrame() const;

  int nameLines() const;

  PageRect linesFrame() const;

  PageRect speedFrame() const;

  PageRect barsFrame() const;

  PageRect figureFrame() const;

  PageRect aloneFrame() const;

  PageRect reduceFrame() const;

  PageRect borderFrame(double width) const;

};


#endif
