#ifndef StrikeBurst_hpp
#define StrikeBurst_hpp

#include "hardwaresound/NoiseBurst.hpp"


class StrikeBurst : public NoiseBurst {
private:
  const double _loudness;
  const double _ringSeconds;

protected:
  double loudnessAt(double second) const override;

  double seconds() const override;

public:
  StrikeBurst(double decibels, double ringSeconds, long long firstFrame, int framesPerSecond);

};


#endif
