#include "SheetNoises.hpp"


SheetNoises::SheetNoises(HardwareNoiseSink* noises) :
  _noises(noises)
{
}

void SheetNoises::connect(HardwareNoiseSink* noises) {
  _noises = noises;
}

void SheetNoises::sheetFed(long long cycle) {
  _noises->writeNoise(cycle, HardwareNoise::SHEET, 1);
}
