#ifndef HardwareWaveforms_hpp
#define HardwareWaveforms_hpp

#include "hardwaresound/Waveform.hpp"


class HardwareWaveforms {
private:
  const Waveform _fans;
  const Waveform _disk;

public:
  HardwareWaveforms();

  HardwareWaveforms(const HardwareWaveforms&) = delete;

  HardwareWaveforms& operator=(const HardwareWaveforms&) = delete;

  const Waveform* fans() const;

  const Waveform* disk() const;

};


#endif
