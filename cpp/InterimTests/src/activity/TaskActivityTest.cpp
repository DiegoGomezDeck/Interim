#include "doctest.h"

#include "activity/TaskActivity.hpp"
#include "microcode/Task.hpp"


TEST_CASE("TaskActivity starts with no cycles counted for any task") {
  const TaskActivity activity;
  CHECK(activity.cycles(Task::EMULATOR) == 0);
  CHECK(activity.cycles(Task::KSEC) == 0);
  CHECK(activity.cycles(Task::TRIDENT_INPUT) == 0);
  CHECK(activity.countedCycles() == 0);
}

TEST_CASE("TaskActivity counts the cycles of each task apart, and all the cycles it counted together") {
  TaskActivity activity;
  activity.countCycle(Task::DWT);
  activity.countCycle(Task::DWT);
  activity.countCycle(Task::KWD);
  CHECK(activity.cycles(Task::DWT) == 2);
  CHECK(activity.cycles(Task::KWD) == 1);
  CHECK(activity.cycles(Task::MRT) == 0);
  CHECK(activity.countedCycles() == 3);
}

TEST_CASE("TaskActivity forgets the cycles it counted when cleared, so the host counts them again for each frame") {
  TaskActivity activity;
  activity.countCycle(Task::ETHER);
  activity.countCycle(Task::CURT);
  activity.clear();
  CHECK(activity.cycles(Task::ETHER) == 0);
  CHECK(activity.cycles(Task::CURT) == 0);
  CHECK(activity.countedCycles() == 0);
}
