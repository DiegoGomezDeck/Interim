#ifndef PixelPerfectScaling_hpp
#define PixelPerfectScaling_hpp

#include "screen/ScreenScaling.hpp"


class PixelPerfectScaling : public ScreenScaling {
public:
  double pointsPerAltoPoint(double fitting, double pixelsPerPoint) const override;

  bool isSmooth() const override;

  PageRect screenViewFrame(const PageRect& page, const PageRect& free, const PageSize& alto, double pixelsPerPoint) const override;

};


#endif
