#include "HardwareWaveforms.hpp"


HardwareWaveforms::HardwareWaveforms() :
  _fans({ Tone(118, -52), Tone(236, -52), Tone(554, -56), Tone(683, -60), Tone(1092, -60) }),
  _disk({ Tone(25, -44), Tone(43, -48), Tone(47, -50), Tone(100, -54), Tone(117, -56), Tone(150, -54) })
{
}

const Waveform* HardwareWaveforms::fans() const {
  return &_fans;
}

const Waveform* HardwareWaveforms::disk() const {
  return &_disk;
}
