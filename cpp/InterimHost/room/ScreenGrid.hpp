#ifndef ScreenGrid_hpp
#define ScreenGrid_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class ScreenGrid {
private:
  const PageRect _area;
  const PageSize _alto;

  static double centringMargin(double room, double length);

  PageSize fittingIn(const PageSize& cell) const;

public:
  ScreenGrid(const PageRect& area, int screens, const PageSize& alto, double gap);

  PageRect frameOf(int screen) const;

};


#endif
