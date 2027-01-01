#include "SeekNoises.hpp"

#include <cstdlib>


SeekNoises::SeekNoises(HardwareNoiseSink* noises) :
  _noises(noises)
{
}

void SeekNoises::connect(HardwareNoiseSink* noises) {
  _noises = noises;
}

HardwareNoise SeekNoises::noiseOf(const DiabloModel& model) {
  return model.cylinders() == DiabloModel::MODEL_44.cylinders() ? HardwareNoise::DIABLO_44_SEEK : HardwareNoise::SEEK;
}

void SeekNoises::seekStarted(long long cycle, DiskUnit, const DiabloModel& model, int from, int to) {
  _noises->writeNoise(cycle, noiseOf(model), std::abs(to - from));
}
