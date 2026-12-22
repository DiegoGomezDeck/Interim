#include "doctest.h"

#include "room/LaneLocks.hpp"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <mutex>
#include <thread>


static bool isFreeOnAnotherThread(LaneLock* lock) {
  bool free = false;
  std::thread other([lock, &free]() {
    free = lock->try_lock();
    if (free) {
      lock->unlock();
    }
  });
  other.join();
  return free;
}

TEST_CASE("LaneLocks gives each lane of a room a lock of its own, which its thread holds while it steps the lane") {
  LaneLocks locks(2);
  CHECK(locks.lane(0) != locks.lane(1));
  CHECK(isFreeOnAnotherThread(locks.lane(0)));
  CHECK(isFreeOnAnotherThread(locks.lane(1)));
}

TEST_CASE("LaneLocks locked holds the lock of every lane, so the host's thread touches the room's Altos while no lane steps, and unlocked frees them all") {
  LaneLocks locks(3);
  locks.lock();
  CHECK_FALSE(isFreeOnAnotherThread(locks.lane(0)));
  CHECK_FALSE(isFreeOnAnotherThread(locks.lane(1)));
  CHECK_FALSE(isFreeOnAnotherThread(locks.lane(2)));
  locks.unlock();
  CHECK(isFreeOnAnotherThread(locks.lane(0)));
  CHECK(isFreeOnAnotherThread(locks.lane(2)));
}

TEST_CASE("LaneLocks waits, to lock the room, for a lane that is stepping to finish its step") {
  LaneLocks         locks(2);
  LaneLock* stepping = locks.lane(1);
  std::atomic<bool> locked(false);
  stepping->lock();
  std::thread host([&locks, &locked]() {
    locks.lock();
    locked = true;
    locks.unlock();
  });
  std::this_thread::sleep_for(std::chrono::milliseconds(20));
  CHECK_FALSE(locked);
  stepping->unlock();
  host.join();
  CHECK(locked);
}

TEST_CASE("LaneLocks lets the host lock the room between two steps of a lane that is late and starts each step as soon as it ends the one before") {
  static const int   HOST_TURNS      = 20;
  static const int   STARVED_STEPS   = 20;
  LaneLocks          locks(1);
  std::atomic<bool>  over(false);
  std::atomic<int>   steps(0);
  int                longestWait = 0;
  std::thread        lane([&locks, &over, &steps]() {
    while (!over) {
      const std::lock_guard<LaneLock> locked(*locks.lane(0));
      steps++;
      std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
  });
  while (steps == 0) {
    std::this_thread::yield();
  }
  for (int turn = 0; turn < HOST_TURNS; turn++) {
    const int                        before = steps;
    const std::lock_guard<LaneLocks> locked(locks);
    longestWait = std::max(longestWait, steps - before);
  }
  over = true;
  lane.join();
  CHECK(longestWait < STARVED_STEPS);
}
