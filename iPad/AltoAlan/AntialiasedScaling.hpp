#ifndef AntialiasedScaling_hpp
#define AntialiasedScaling_hpp

#include "ScreenScaling.hpp"


class AntialiasedScaling : public ScreenScaling {
public:
  double pointsPerAltoPoint(double fitting, double pixelsPerPoint) const override;

  bool isSmooth() const override;

};


#endif
