#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "microcode/Tasks.hpp"
#include "snapshot/SnapshotCopy.hpp"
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

TEST_CASE("PriorityEncoder restored from a snapshot has the wakeups it was saved with") {
  PriorityEncoder saved;
  saved.assertWakeup(Task::DWT);
  saved.assertWakeup(Task::KSEC);
  PriorityEncoder restored;
  restored.assertWakeup(Task::MRT);
  SnapshotCopy::copy(saved, &restored);
  for (int task = 0; task < Tasks::COUNT; task++) {
    CHECK(restored.hasWakeup((Task) task) == saved.hasWakeup((Task) task));
  }
  CHECK(restored.hasWakeup(Task::DWT));
  CHECK(!restored.hasWakeup(Task::MRT));
}
