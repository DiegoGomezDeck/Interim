#ifndef PanelGround_hpp
#define PanelGround_hpp

#include "panels/PageRect.hpp"


class PanelGround {
private:
  static constexpr double ROUNDING = 0.01;

  static double outwards(double side, double safeSide, double pageSide);

public:
  static PageRect of(const PageRect& page, const PageRect& safe, const PageRect& panel);

};


#endif
