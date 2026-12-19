#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "microcode/Task.hpp"


TEST_CASE("PriorityEncoder tells whether a task requests wakeup: only the emulator after reset, then whatever devices assert and remove") {
  PriorityEncoder wakeups;
  CHECK(wakeups.hasWakeup(Task::EMULATOR));
  CHECK(!wakeups.hasWakeup(Task::MRT));
  wakeups.assertWakeup(Task::MRT);
  CHECK(wakeups.hasWakeup(Task::MRT));
  wakeups.removeWakeup(Task::MRT);
  CHECK(!wakeups.hasWakeup(Task::MRT));
}
