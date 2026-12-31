#include "doctest.h"

#include "room/TurnBell.hpp"

#include <atomic>
#include <chrono>
#include <thread>


static const std::chrono::milliseconds LONG_AFTER_IT_SLEEPS = std::chrono::milliseconds(20);

TEST_CASE("TurnBell counts its rings, and lets through at once who awaits a ring that has sounded") {
  TurnBell bell;
  CHECK(bell.rings() == 0);
  bell.ring();
  CHECK(bell.rings() == 1);
  bell.awaitRingAfter(0);
  CHECK(bell.rings() == 1);
}

TEST_CASE("TurnBell holds a thread until the next ring, also one that waits so long that it sleeps") {
  TurnBell          bell;
  std::atomic<bool> through(false);
  std::thread       waiting([&bell, &through]() {
    bell.awaitRingAfter(0);
    through = true;
  });
  std::this_thread::sleep_for(LONG_AFTER_IT_SLEEPS);
  CHECK_FALSE(through);
  bell.ring();
  waiting.join();
  CHECK(through);
}

TEST_CASE("TurnBell loses no ring between two threads that ring each other by turns") {
  static const long long TURNS = 20000;
  TurnBell               ping;
  TurnBell               pong;
  std::thread            other([&ping, &pong]() {
    for (long long turn = 0; turn < TURNS; turn++) {
      ping.awaitRingAfter(turn);
      pong.ring();
    }
  });
  for (long long turn = 0; turn < TURNS; turn++) {
    ping.ring();
    pong.awaitRingAfter(turn);
  }
  other.join();
  CHECK(pong.rings() == TURNS);
}
