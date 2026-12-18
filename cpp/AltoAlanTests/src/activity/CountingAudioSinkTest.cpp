#include "doctest.h"

#include "activity/AudioActivity.hpp"
#include "activity/CountingAudioSink.hpp"
#include "fakes/AudioSinkSpy.hpp"

#include <vector>


TEST_CASE("CountingAudioSink passes each sample of the DAC to the sink it decorates, in order, and counts it into an AudioActivity") {
  const std::vector<unsigned short> samples = {0100000, 0, 0177777};
  AudioSinkSpy                      sink;
  AudioActivity                     activity;
  CountingAudioSink                 counting(&sink, &activity);
  for (unsigned short sample : samples) {
    counting.writeSample(sample);
  }
  CHECK(sink.samples() == samples);
  CHECK(activity.samples() == 3);
}
