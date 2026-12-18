#include "doctest.h"

#include "activity/AudioActivity.hpp"


TEST_CASE("AudioActivity starts with no samples counted") {
  const AudioActivity activity;
  CHECK(activity.samples() == 0);
}

TEST_CASE("AudioActivity counts the samples, and forgets them when cleared") {
  AudioActivity activity;
  activity.countSample();
  activity.countSample();
  CHECK(activity.samples() == 2);
  activity.clear();
  CHECK(activity.samples() == 0);
}
