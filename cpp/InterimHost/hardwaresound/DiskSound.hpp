#ifndef DiskSound_hpp
#define DiskSound_hpp

#include "hardwaresound/AltoVoice.hpp"
#include "hardwaresound/ShapedNoise.hpp"
#include "hardwaresound/Waveform.hpp"


class DiskSound {
public:
  static constexpr double TURNS_PER_SECOND = 25;

private:
  static constexpr double FASTEST               = 29.3 / TURNS_PER_SECOND;
  static constexpr double GAINING_SECONDS       = 4.7;
  static constexpr double TURNS_LOST_PER_SECOND = 2.7;

  const Waveform* const _tones;
  const double          _framesPerSecond;
  const double          _pace;
  ShapedNoise           _air;
  double                _turn;
  double                _speed;

public:
  DiskSound(const Waveform* tones, const AltoVoice& voice, int framesPerSecond);

  void startAtFullSpeed();

  bool isStill() const;

  bool isAtFullSpeed() const;

  double next(bool isPowered);

};


#endif
