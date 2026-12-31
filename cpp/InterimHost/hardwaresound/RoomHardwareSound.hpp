#ifndef RoomHardwareSound_hpp
#define RoomHardwareSound_hpp

#include "audio/SoundSource.hpp"
#include "hardwaresound/AltoHardwareSound.hpp"
#include "hardwaresound/HardwareNoiseSink.hpp"
#include "hardwaresound/HardwareWaveforms.hpp"

#include <vector>


class RoomHardwareSound : public SoundSource {
private:
  static constexpr double FURTHER_AWAY = -12;

  const HardwareWaveforms         _waveforms;
  std::vector<AltoHardwareSound*> _altos;
  const float                     _furtherAway;
  int                             _focused;
  bool                            _isOn;

  float loudnessOf(int alto) const;

public:
  RoomHardwareSound(int altos, int framesPerSecond);

  RoomHardwareSound(const RoomHardwareSound&) = delete;

  RoomHardwareSound& operator=(const RoomHardwareSound&) = delete;

  ~RoomHardwareSound();

  HardwareNoiseSink* noisesOf(int alto) const;

  void focus(int alto);

  void switchTo(bool on);

  bool isOn() const;

  float nextLevel() override;

};


#endif
