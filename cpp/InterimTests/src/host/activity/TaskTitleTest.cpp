#include "doctest.h"

#include "activity/TaskTitle.hpp"
#include "microcode/Task.hpp"


TEST_CASE("TaskTitle titles the Trident tasks Trident output and Trident input, as manual appendix J's Trident Disk Controller 3 and 17B serve its output and input FIFOs") {
  CHECK(TaskTitle::of(Task::TRIDENT_OUTPUT) == "Trident output");
  CHECK(TaskTitle::of(Task::TRIDENT_INPUT)  == "Trident input");
}
