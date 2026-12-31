#include "SeekNoises.hpp"

#include <cstdlib>


SeekNoises::SeekNoises(HardwareNoiseSink* noises) :
  _noises(noises)
{
}

void SeekNoises::connect(HardwareNoiseSink* noises) {
  _noises = noises;
}

void SeekNoises::seekStarted(long long cycle, DiskUnit, int from, int to) {
  _noises->writeNoise(cycle, HardwareNoise::SEEK, std::abs(to - from));
}
