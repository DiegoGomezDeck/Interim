#ifndef SeekBurst_hpp
#define SeekBurst_hpp

#include "hardwaresound/NoiseBurst.hpp"


class SeekBurst : public NoiseBurst {
private:
  static constexpr double LOUDEST_MEASURED_TRACKS = 26;
  static constexpr double LOUDEST                 = 1.4;
  static constexpr double ECHO_SECONDS            = 0.022;

  const double _risingSeconds;
  const double _travelSeconds;
  const double _loudness;

  static double travelSecondsOf(int tracks);

protected:
  double loudnessAt(double second) const override;

  double seconds() const override;

public:
  SeekBurst(int tracks, long long firstFrame, int framesPerSecond);

};


#endif
