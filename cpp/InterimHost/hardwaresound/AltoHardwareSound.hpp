#ifndef AltoHardwareSound_hpp
#define AltoHardwareSound_hpp

#include "audio/SoundSource.hpp"
#include "disk/DiabloModel.hpp"
#include "hardwaresound/AltoVoice.hpp"
#include "hardwaresound/DiskSound.hpp"
#include "hardwaresound/DoverSound.hpp"
#include "hardwaresound/Fade.hpp"
#include "hardwaresound/FanSound.hpp"
#include "hardwaresound/HardwareNoiseSink.hpp"
#include "hardwaresound/HardwareWaveforms.hpp"
#include "hardwaresound/NoiseBursts.hpp"
#include "hardwaresound/NoiseSchedule.hpp"


class AltoHardwareSound : public SoundSource, public HardwareNoiseSink {
public:
  static constexpr double VOLUME     = 10;
  static constexpr double BACKGROUND = -6;

private:
  static constexpr double STRIKE_VOLUME       = -4;
  static constexpr double STRIKE_SECONDS      = 0.016;
  static constexpr double STRIKE_RING_SECONDS = 0.011;
  static constexpr double LOAD_VOLUME         = 5;
  static constexpr double LOAD_RING_SECONDS   = 0.035;
  static constexpr double KNOCK_VOLUME        = 0;
  static constexpr double KNOCK_RING_SECONDS  = 0.045;
  static constexpr double KNOCK_SECONDS       = 0.09;
  static constexpr double STOPPED_SECONDS     = 0.25;
  static constexpr double PRESENCE_SECONDS    = 0.05;
  static constexpr double BACKGROUND_SECONDS  = 0.1;

  const int     _framesPerSecond;
  NoiseSchedule _schedule;
  FanSound      _fans;
  DiskSound     _disk;
  DoverSound    _dover;
  NoiseBursts   _seeks;
  NoiseBursts   _headLoads;
  NoiseBursts   _strikes;
  NoiseBursts   _knocks;
  bool          _isPowered;
  bool          _wasEverHeard;
  int           _disks;
  double        _disksLoudness;
  long long     _lastRunningFrame;
  long long     _lastPrintingFrame;
  long long     _nextStrikeFrame;
  bool          _hearsFansAndMotors;
  Fade          _presence;
  Fade          _fansLoudness;
  Fade          _motorsLoudness;

  long long framesIn(double seconds) const;

  void forgetWhatNobodyHeard(long long cycle);

  void running(int disks);

  void switchOff();

  void seek(long long frame, const DiabloModel& model, int tracks);

  void strike(long long frame);

  void feedSheet(long long frame);

  void loadHeads();

  bool isPresent() const;

  bool isPrinting() const;

  bool areMotorsHeard() const;

  double nextOfFansAndDover();

  double nextOfDisk();

public:
  AltoHardwareSound(const HardwareWaveforms* waveforms, const AltoVoice& voice, int framesPerSecond);

  AltoHardwareSound(const AltoHardwareSound&) = delete;

  AltoHardwareSound& operator=(const AltoHardwareSound&) = delete;

  void writeNoise(long long cycle, HardwareNoise noise, int size) override;

  void hearFansAndMotors(bool areHeard);

  float nextLevel() override;

};


#endif
