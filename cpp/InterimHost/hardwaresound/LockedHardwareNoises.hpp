#ifndef LockedHardwareNoises_hpp
#define LockedHardwareNoises_hpp

#include "hardwaresound/HardwareNoiseSink.hpp"

#include <mutex>


class LockedHardwareNoises : public HardwareNoiseSink {
private:
  HardwareNoiseSink* const _noises;
  std::mutex* const        _mutex;

public:
  LockedHardwareNoises(HardwareNoiseSink* noises, std::mutex* mutex);

  void writeNoise(long long cycle, HardwareNoise noise, int size) override;

};


#endif
