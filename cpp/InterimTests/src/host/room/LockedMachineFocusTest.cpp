#include "doctest.h"

#include "fakes/RoomLockSpy.hpp"
#include "room/LockedMachineFocus.hpp"
#include "room/MachineFocus.hpp"

#include <vector>


class LockWatchingFocus : public MachineFocus {
private:
  const RoomLockSpy* const _lock;
  std::vector<bool>        _lockedAtEachCall;

public:
  explicit LockWatchingFocus(const RoomLockSpy* lock) :
    _lock(lock),
    _lockedAtEachCall()
  {
  }

  void focus(int machine) override {
    _lockedAtEachCall.push_back(machine >= 0 && _lock->isLocked());
  }

  void overview() override {
    _lockedAtEachCall.push_back(_lock->isLocked());
  }

  const std::vector<bool>& lockedAtEachCall() const {
    return _lockedAtEachCall;
  }

};

TEST_CASE("LockedMachineFocus focuses and goes back to the overview with the room locked, so no lane steps an Alto while its focus moves its input and sound") {
  RoomLockSpy        lock;
  LockWatchingFocus  focus(&lock);
  LockedMachineFocus locked(&focus, &lock);
  locked.focus(1);
  locked.overview();
  CHECK(focus.lockedAtEachCall() == std::vector<bool>{ true, true });
  CHECK_FALSE(lock.isLocked());
  CHECK(lock.locks() == 2);
}
