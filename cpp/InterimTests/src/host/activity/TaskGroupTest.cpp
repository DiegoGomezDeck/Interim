#include "doctest.h"

#include "activity/TaskGroup.hpp"
#include "microcode/Task.hpp"


TEST_CASE("TaskGroup groups the tasks by the hardware they serve: the disk's, the Trident's among them, the display's, the Ethernet's and the memory refresh, the emulator on its own and the rest as other") {
  CHECK(TaskGroup::of(Task::EMULATOR)       == "emulator");
  CHECK(TaskGroup::of(Task::KSEC)           == "disk");
  CHECK(TaskGroup::of(Task::KWD)            == "disk");
  CHECK(TaskGroup::of(Task::TRIDENT_OUTPUT) == "disk");
  CHECK(TaskGroup::of(Task::TRIDENT_INPUT)  == "disk");
  CHECK(TaskGroup::of(Task::ETHER)          == "Ethernet");
  CHECK(TaskGroup::of(Task::MRT)            == "memory refresh");
  CHECK(TaskGroup::of(Task::DWT)            == "display");
  CHECK(TaskGroup::of(Task::CURT)           == "display");
  CHECK(TaskGroup::of(Task::DHT)            == "display");
  CHECK(TaskGroup::of(Task::DVT)            == "display");
  CHECK(TaskGroup::of(Task::PART)           == "other");
  CHECK(TaskGroup::of(Task::ORBIT)          == "other");
  CHECK(TaskGroup::of(Task::UNUSED_6)       == "other");
}
