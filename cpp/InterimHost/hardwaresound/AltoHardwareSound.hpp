#ifndef AltoHardwareSound_hpp
#define AltoHardwareSound_hpp

#include "audio/SoundSource.hpp"
#include "hardwaresound/DiskSound.hpp"
#include "hardwaresound/FanSound.hpp"
#include "hardwaresound/HardwareNoiseSink.hpp"
#include "hardwaresound/HardwareWaveforms.hpp"
#include "hardwaresound/NoiseBursts.hpp"
#include "hardwaresound/NoiseSchedule.hpp"


class AltoHardwareSound : public SoundSource, public HardwareNoiseSink {
public:
  static constexpr double VOLUME = 10;

private:
  static constexpr double STRIKE_VOLUME       = -4;
  static constexpr double STRIKE_SECONDS      = 0.016;
  static constexpr double STRIKE_RING_SECONDS = 0.011;
  static constexpr double LOAD_VOLUME         = 5;
  static constexpr double LOAD_RING_SECONDS   = 0.035;
  static constexpr double STOPPED_SECONDS     = 0.25;
  static constexpr double FADE_SECONDS        = 0.05;

  const int     _framesPerSecond;
  NoiseSchedule _schedule;
  FanSound      _fans;
  DiskSound     _disk;
  NoiseBursts   _seeks;
  NoiseBursts   _headLoads;
  NoiseBursts   _strikes;
  bool          _isPowered;
  bool          _wasEverHeard;
  int           _disks;
  double        _disksLoudness;
  long long     _lastRunningFrame;
  long long     _nextStrikeFrame;
  double        _presence;

  long long framesIn(double seconds) const;

  void forgetWhatNobodyHeard(long long cycle);

  void running(int disks);

  void switchOff();

  void strike(long long frame);

  void loadHeads();

  bool isPresent() const;

  double nextOfDisk();

public:
  AltoHardwareSound(const HardwareWaveforms* waveforms, int framesPerSecond);

  AltoHardwareSound(const AltoHardwareSound&) = delete;

  AltoHardwareSound& operator=(const AltoHardwareSound&) = delete;

  void writeNoise(long long cycle, HardwareNoise noise, int size) override;

  float nextLevel() override;

};


#endif
