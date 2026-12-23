#ifndef AltoTitleLayout_hpp
#define AltoTitleLayout_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class AltoTitleLayout {
private:
  static constexpr double PADDING       = 6;
  static constexpr double SPEED_PADDING = 5;
  static constexpr double BARS_LENGTH   = 119;
  static constexpr double BARS_MARGIN   = 1;
  static constexpr double FIGURE_LENGTH = 34;
  static constexpr double ICON_LENGTH   = 24;

  const PageSize _title;
  const double   _nameLength;

  static double speedLength(bool withBars);

  static double wholeLength(double nameLength, bool withBars);

  double nameLength() const;

public:
  AltoTitleLayout(const PageSize& title, double nameLength);

  static double lengthFor(double nameLength, double available);

  bool showsBars() const;

  PageRect nameFrame() const;

  PageRect speedFrame() const;

  PageRect barsFrame() const;

  PageRect figureFrame() const;

  PageRect aloneFrame() const;

};


#endif
