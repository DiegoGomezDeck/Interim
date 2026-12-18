#ifndef ScreenScaling_hpp
#define ScreenScaling_hpp


class ScreenScaling {
public:
  virtual ~ScreenScaling() {
  }

  virtual double pointsPerAltoPoint(double fitting, double pixelsPerPoint) const = 0;

  virtual bool isSmooth() const = 0;

};


#endif
