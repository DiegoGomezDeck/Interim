#ifndef ScreenGrid_hpp
#define ScreenGrid_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"

#include <optional>


class ScreenGrid {
private:
  const PageRect _area;
  const int      _screens;
  const PageSize _alto;
  const double   _gap;
  const double   _caption;
  const int      _columns;
  const PageSize _screen;

  static double centringMargin(double room, double length);

  int widestColumns() const;

  int rowsOf(int columns) const;

  PageSize screenIn(int columns) const;

  double shareOf(double length, int parts) const;

  int screensInRow(int row) const;

  double lengthOf(double screenLength, int count) const;

  double captionedHeight() const;

  PageSize fittingIn(const PageSize& cell) const;

public:
  ScreenGrid(const PageRect& area, int screens, const PageSize& alto, double gap, double caption);

  int columns() const;

  int rows() const;

  PageRect frameOf(int screen) const;

  PageRect captionOf(int screen) const;

  std::optional<int> screenAt(const PagePoint& point) const;

};


#endif
