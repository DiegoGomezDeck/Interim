#ifndef DoverSound_hpp
#define DoverSound_hpp

#include "hardwaresound/AltoVoice.hpp"
#include "hardwaresound/ShapedNoise.hpp"


class DoverSound {
private:
  static constexpr double START_SECONDS = 0.25;
  static constexpr double STOP_SECONDS  = 0.6;

  const int   _framesPerSecond;
  ShapedNoise _air;
  double      _speed;

public:
  DoverSound(const AltoVoice& voice, int framesPerSecond);

  DoverSound(const DoverSound&) = delete;

  DoverSound& operator=(const DoverSound&) = delete;

  bool isStill() const;

  double next(bool isPrinting);

};


#endif
