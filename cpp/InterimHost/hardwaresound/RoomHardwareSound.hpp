#ifndef RoomHardwareSound_hpp
#define RoomHardwareSound_hpp

#include "audio/FocusLoudness.hpp"
#include "audio/SoundSource.hpp"
#include "hardwaresound/AltoHardwareSound.hpp"
#include "hardwaresound/HardwareNoiseSink.hpp"
#include "hardwaresound/HardwareWaveforms.hpp"

#include <vector>


class RoomHardwareSound : public SoundSource {
private:
  const HardwareWaveforms         _waveforms;
  std::vector<AltoHardwareSound*> _altos;
  FocusLoudness                   _loudness;
  bool                            _isOn;
  bool                            _areFansAndMotorsOn;

public:
  RoomHardwareSound(int altos, int framesPerSecond);

  RoomHardwareSound(const RoomHardwareSound&) = delete;

  RoomHardwareSound& operator=(const RoomHardwareSound&) = delete;

  ~RoomHardwareSound();

  HardwareNoiseSink* noisesOf(int alto) const;

  void focus(int alto);

  void switchTo(bool on);

  bool isOn() const;

  void switchFansAndMotorsTo(bool on);

  bool areFansAndMotorsOn() const;

  float nextLevel() override;

};


#endif
