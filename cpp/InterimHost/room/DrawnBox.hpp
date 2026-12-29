#ifndef DrawnBox_hpp
#define DrawnBox_hpp

#include "panels/PageRect.hpp"


class DrawnBox {
private:
  PageRect _rect;
  double   _corner;
  int      _color;
  double   _edge;

public:
  DrawnBox(const PageRect& rect, double corner, int color, double edge);

  const PageRect& rect() const;

  double corner() const;

  int color() const;

  double edge() const;

};


#endif
