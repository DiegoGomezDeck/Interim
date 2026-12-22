#ifndef ScreenScaling_hpp
#define ScreenScaling_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class ScreenScaling {
protected:
  static double centringMargin(double room, double length, double pixelsPerPoint);

public:
  virtual ~ScreenScaling() {
  }

  virtual double pointsPerAltoPoint(double fitting, double pixelsPerPoint) const = 0;

  virtual PageRect screenViewFrame(const PageRect& page, const PageRect& free, const PageSize& alto, double pixelsPerPoint) const = 0;

  bool isSmooth(double fitting, double pixelsPerPoint) const;

  PageRect screenIn(const PageRect& page, const PageRect& free, const PageSize& alto, double pixelsPerPoint) const;

  PageRect screenInView(const PageRect& view, const PageSize& alto, double pixelsPerPoint) const;

};


#endif
