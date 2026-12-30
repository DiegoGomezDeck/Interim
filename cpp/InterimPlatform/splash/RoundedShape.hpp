#ifndef RoundedShape_hpp
#define RoundedShape_hpp

#include "panels/PageRect.hpp"


class RoundedShape {
private:
  static const int SAMPLES = 8;

  PageRect _rect;
  double   _corner;

  double sideAt(double y) const;

  bool isInARoundedCorner(int x, int y) const;

  static double overlap(double from, double to, int pixel);

public:
  RoundedShape(const PageRect& rect, double corner);

  const PageRect& rect() const;

  RoundedShape insetBy(double edge) const;

  double coverageOf(int x, int y) const;

  PageRect reachedBlurred(double blur) const;

  double blurredAt(int x, int y, double blur) const;

};


#endif
