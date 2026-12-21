#include "doctest.h"

#include "room/LaneLocks.hpp"

#include <atomic>
#include <chrono>
#include <mutex>
#include <thread>


static bool isFreeOnAnotherThread(std::mutex* mutex) {
  bool free = false;
  std::thread other([mutex, &free]() {
    free = mutex->try_lock();
    if (free) {
      mutex->unlock();
    }
  });
  other.join();
  return free;
}

TEST_CASE("LaneLocks gives each lane of a room a mutex of its own, which its thread holds while it steps the lane") {
  LaneLocks locks(2);
  CHECK(locks.lane(0) != locks.lane(1));
  CHECK(isFreeOnAnotherThread(locks.lane(0)));
  CHECK(isFreeOnAnotherThread(locks.lane(1)));
}

TEST_CASE("LaneLocks locked holds the mutex of every lane, so the host's thread touches the room's Altos while no lane steps, and unlocked frees them all") {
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
  std::mutex*       stepping = locks.lane(1);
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
