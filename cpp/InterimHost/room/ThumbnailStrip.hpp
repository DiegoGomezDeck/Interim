#ifndef ThumbnailStrip_hpp
#define ThumbnailStrip_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class ThumbnailStrip {
protected:
  static double thicknessAlong(double length);

public:
  static const ThumbnailStrip& of(const PageSize& page, int machines);

  virtual ~ThumbnailStrip() {
  }

  virtual PageRect focusAreaOf(const PageRect& page, double gap) const = 0;

  virtual PageRect stripOf(const PageRect& page) const = 0;

};


#endif
