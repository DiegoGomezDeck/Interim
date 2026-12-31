#ifndef FanSound_hpp
#define FanSound_hpp

#include "hardwaresound/AltoVoice.hpp"
#include "hardwaresound/ShapedNoise.hpp"
#include "hardwaresound/Waveform.hpp"


class FanSound {
private:
  static constexpr double START_SECONDS = 1;

  const Waveform* const _tones;
  const double          _framesPerSecond;
  const double          _pace;
  ShapedNoise           _air;
  double                _turn;
  double                _speed;

public:
  FanSound(const Waveform* tones, const AltoVoice& voice, int framesPerSecond);

  void startAtFullSpeed();

  bool isStill() const;

  double next(bool isPowered);

};


#endif
