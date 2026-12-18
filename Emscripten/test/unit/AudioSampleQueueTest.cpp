#include "doctest.h"

#include "AudioSampleQueue.hpp"


TEST_CASE("AudioSampleQueue is empty until a sample is added") {
  AudioSampleQueue queue(4);

  CHECK(queue.isEmpty());
  queue.add(0100000);
  CHECK(!queue.isEmpty());
}

TEST_CASE("AudioSampleQueue removes its samples in the order they were added") {
  AudioSampleQueue queue(4);
  queue.add(1);
  queue.add(2);
  queue.add(3);

  CHECK(queue.remove() == 1);
  CHECK(queue.remove() == 2);
  CHECK(queue.remove() == 3);
  CHECK(queue.isEmpty());
}

TEST_CASE("AudioSampleQueue keeps its newest samples when full: a sample added drops the oldest") {
  AudioSampleQueue queue(3);
  queue.add(1);
  queue.add(2);
  queue.add(3);
  queue.add(4);
  queue.add(5);

  CHECK(queue.remove() == 3);
  CHECK(queue.remove() == 4);
  CHECK(queue.remove() == 5);
  CHECK(queue.isEmpty());
}
