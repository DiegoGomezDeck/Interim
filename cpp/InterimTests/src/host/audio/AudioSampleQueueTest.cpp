#include "doctest.h"

#include "audio/AudioSampleQueue.hpp"

#include <vector>


static std::vector<long long> removeCycles(AudioSampleQueue& queue) {
  std::vector<long long> cycles;
  while (!queue.isEmpty()) {
    cycles.push_back(queue.remove().cycle());
  }
  return cycles;
}

TEST_CASE("AudioSampleQueue is empty until a sample is added") {
  AudioSampleQueue queue(4);

  CHECK(queue.isEmpty());
  queue.add({0, 0100000});
  CHECK(!queue.isEmpty());
}

TEST_CASE("AudioSampleQueue removes its samples, each with its cycle, in the order they were added") {
  AudioSampleQueue queue(4);
  queue.add({10, 1});
  queue.add({20, 2});
  queue.add({30, 3});

  const StampedSample first = queue.remove();
  CHECK(first.cycle() == 10);
  CHECK(first.sample() == 1);
  CHECK(removeCycles(queue) == std::vector<long long>({20, 30}));
}

TEST_CASE("AudioSampleQueue keeps its newest samples when full: a sample added drops the oldest") {
  AudioSampleQueue queue(3);
  queue.add({1, 1});
  queue.add({2, 2});
  queue.add({3, 3});
  queue.add({4, 4});
  queue.add({5, 5});

  CHECK(removeCycles(queue) == std::vector<long long>({3, 4, 5}));
}

TEST_CASE("AudioSampleQueue removes its newest samples, the ones stored after a cycle, and keeps the ones stored by it") {
  AudioSampleQueue queue(4);
  queue.add({10, 1});
  queue.add({20, 2});
  queue.add({30, 3});
  queue.removeStoredAfter(20);

  CHECK(removeCycles(queue) == std::vector<long long>({10, 20}));
  queue.add({40, 4});
  queue.removeStoredAfter(5);
  CHECK(queue.isEmpty());
}

TEST_CASE("AudioSampleQueue shows its first sample, the oldest, without removing it") {
  AudioSampleQueue queue(4);
  queue.add({10, 1});
  queue.add({20, 2});

  CHECK(queue.first().cycle() == 10);
  CHECK(queue.first().sample() == 1);
  CHECK(removeCycles(queue) == std::vector<long long>({10, 20}));
}
