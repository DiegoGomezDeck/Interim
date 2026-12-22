#ifndef AltoPage_hpp
#define AltoPage_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "screen/ScreenScaling.hpp"


class AltoPage {
private:
  PageRect _rect;
  PageSize _alto;
  double   _pixelsPerPoint;

  double onWholePixel(double place) const;

public:
  AltoPage(const PageRect& rect, const PageSize& alto, double pixelsPerPoint);

  const PageRect& rect() const;

  const PageSize& alto() const;

  AltoPage withRect(const PageRect& rect) const;

  double zoomFor(const ScreenScaling& scaling, double fitting) const;

  PageSize screenAt(double zoom) const;

  PageRect placed(double x, double y, double zoom) const;

  PageRect centred(double zoom) const;

};


#endif
