#include "doctest.h"

#include "activity/AudioActivity.hpp"
#include "activity/CountingAudioSink.hpp"
#include "fakes/AudioSinkSpy.hpp"

#include <vector>


TEST_CASE("CountingAudioSink passes each sample of the DAC to the sink it decorates, in order, with its cycle, and counts it into an AudioActivity") {
  const std::vector<long long>      cycles  = {3, 5, 8};
  const std::vector<unsigned short> samples = {0100000, 0, 0177777};
  AudioSinkSpy                      sink;
  AudioActivity                     activity;
  CountingAudioSink                 counting(&sink, &activity);
  for (size_t index = 0; index < samples.size(); index++) {
    counting.writeSample(cycles[index], samples[index]);
  }
  CHECK(sink.cycles() == cycles);
  CHECK(sink.samples() == samples);
  CHECK(activity.samples() == 3);
}
