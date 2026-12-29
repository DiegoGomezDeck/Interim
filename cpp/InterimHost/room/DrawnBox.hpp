#ifndef DrawnBox_hpp
#define DrawnBox_hpp

#include "panels/PageRect.hpp"
#include "room/BoxShadow.hpp"


class DrawnBox {
private:
  PageRect  _rect;
  double    _corner;
  int       _color;
  double    _edge;
  BoxShadow _shadow;

  DrawnBox(const PageRect& rect, double corner, int color, double edge, const BoxShadow& shadow);

public:
  DrawnBox(const PageRect& rect, double corner, int color, double edge);

  static DrawnBox shadowOf(const PageRect& rect, double corner, const BoxShadow& shadow);

  DrawnBox placedIn(const PageRect& rect, double scale) const;

  const PageRect& rect() const;

  double corner() const;

  int color() const;

  double edge() const;

  bool isAShadow() const;

  const BoxShadow& shadow() const;

};


#endif
