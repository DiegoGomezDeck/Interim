#include "ResamplingAudioSink.hpp"


float ResamplingAudioSink::level(unsigned short sample) {
  return ((float) sample - MID_SCALE) / MID_SCALE;
}

void ResamplingAudioSink::writeSample(unsigned short sample) {
}
