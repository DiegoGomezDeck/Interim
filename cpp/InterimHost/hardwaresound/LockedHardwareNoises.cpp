#include "LockedHardwareNoises.hpp"


LockedHardwareNoises::LockedHardwareNoises(HardwareNoiseSink* noises, std::mutex* mutex) :
  _noises(noises),
  _mutex(mutex)
{
}

void LockedHardwareNoises::writeNoise(long long cycle, HardwareNoise noise, int size) {
  const std::lock_guard<std::mutex> lock(*_mutex);
  _noises->writeNoise(cycle, noise, size);
}
