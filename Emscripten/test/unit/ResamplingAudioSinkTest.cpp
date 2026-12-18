#include "doctest.h"

#include "ResamplingAudioSink.hpp"


TEST_CASE("ResamplingAudioSink hears a sample as unsigned 16 bits, as ContrAlto 2: 100000B is silence, 0 is -1, 177777B just under 1") {
  CHECK(ResamplingAudioSink::level(0100000) == 0.0f);
  CHECK(ResamplingAudioSink::level(0) == -1.0f);
  CHECK(ResamplingAudioSink::level(0177777) == 32767.0f / 32768.0f);
  CHECK(ResamplingAudioSink::level(0140000) == 0.5f);
}
