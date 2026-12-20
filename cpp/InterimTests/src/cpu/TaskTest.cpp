#include "doctest.h"

#include "microcode/Task.hpp"


TEST_CASE("Task numbers the standard tasks as manual appendix D does, from the emulator, 0 and lowest priority, to KWD, 16B") {
  CHECK((int) Task::EMULATOR == 0);
  CHECK((int) Task::KSEC     == 4);
  CHECK((int) Task::ETHER    == 7);
  CHECK((int) Task::MRT      == 010);
  CHECK((int) Task::DWT      == 011);
  CHECK((int) Task::CURT     == 012);
  CHECK((int) Task::DHT      == 013);
  CHECK((int) Task::DVT      == 014);
  CHECK((int) Task::PART     == 015);
  CHECK((int) Task::KWD      == 016);
}

TEST_CASE("Task numbers the Orbit task 1, as manual appendix J does") {
  CHECK((int) Task::ORBIT == 1);
}

TEST_CASE("Task names every one of the 16 task numbers, the unused ones of manual appendix D too, so that any task number is a Task") {
  CHECK((int) Task::UNUSED_2 == 2);
  CHECK((int) Task::UNUSED_5 == 5);
  CHECK((int) Task::UNUSED_6 == 6);
}

TEST_CASE("Task numbers the Trident disk tasks as manual appendix J and the Trident memo do: 3 serves the output FIFO and 17B, the highest priority, the input FIFO") {
  CHECK((int) Task::TRIDENT_OUTPUT == 3);
  CHECK((int) Task::TRIDENT_INPUT  == 017);
}
