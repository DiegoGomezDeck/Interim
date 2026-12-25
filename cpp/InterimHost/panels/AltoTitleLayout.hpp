#ifndef AltoTitleLayout_hpp
#define AltoTitleLayout_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class AltoTitleLayout {
private:
  static constexpr int    MOST_BARS     = 40;
  static constexpr double PADDING       = 6;
  static constexpr double SPEED_PADDING = 5;
  static constexpr double BAR_WIDTH     = 2;
  static constexpr double BAR_GAP       = 1;
  static constexpr double BARS_MARGIN   = 1;
  static constexpr double FIGURE_LENGTH = 34;
  static constexpr double ICON_LENGTH   = 24;

  const PageSize _title;
  const double   _nameLength;

  double barsLength() const;

  double speedLength() const;

public:
  AltoTitleLayout(const PageSize& title, double nameLength);

  int bars() const;

  PageRect nameFrame() const;

  PageRect speedFrame() const;

  PageRect barsFrame() const;

  PageRect figureFrame() const;

  PageRect aloneFrame() const;

};


#endif
