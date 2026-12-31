#include "doctest.h"

#include "activity/AudioActivity.hpp"


TEST_CASE("AudioActivity starts with no samples counted") {
  const AudioActivity activity;
  CHECK(activity.samples() == 0);
}

TEST_CASE("AudioActivity counts the samples, and forgets them when cleared") {
  AudioActivity activity;
  activity.countSample(0100000);
  activity.countSample(0100000);
  CHECK(activity.samples() == 2);
  activity.clear();
  CHECK(activity.samples() == 0);
}

TEST_CASE("AudioActivity tells how far apart the samples are, nothing for a level that does not move, and forgets it when cleared") {
  AudioActivity activity;
  activity.countSample(0100000);
  CHECK(activity.swing() == 0);
  activity.countSample(0100000);
  CHECK(activity.swing() == 0);
  activity.countSample(0120000);
  activity.countSample(0077000);
  CHECK(activity.swing() == 0120000 - 0077000);
  activity.clear();
  CHECK(activity.swing() == 0);
}
