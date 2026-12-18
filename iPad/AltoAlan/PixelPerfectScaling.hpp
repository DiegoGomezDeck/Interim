#ifndef PixelPerfectScaling_hpp
#define PixelPerfectScaling_hpp

#include "ScreenScaling.hpp"


class PixelPerfectScaling : public ScreenScaling {
public:
  double pointsPerAltoPoint(double fitting, double pixelsPerPoint) const override;

  bool isSmooth() const override;

};


#endif
