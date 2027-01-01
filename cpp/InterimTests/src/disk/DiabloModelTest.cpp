#include "doctest.h"

#include "disk/DiabloModel.hpp"


TEST_CASE("DiabloModel 31 seeks in 15 + 8.6 * sqrt(dt) ms, dt the tracks the arm travels, as the Alto Hardware Manual's Fig. 7 gives its seek time: 23.6 ms for 1 track, 32.2 ms for 4, 137.2 ms for 202, from cylinder 0 to the last one") {
  CHECK(DiabloModel::MODEL_31.seekNanoseconds(1) == 23600000);
  CHECK(DiabloModel::MODEL_31.seekNanoseconds(4) == 32200000);
  CHECK(DiabloModel::MODEL_31.seekNanoseconds(202) == 137228965);
}

TEST_CASE("DiabloModel 44 seeks in 8 + 3 * sqrt(dt) ms, as the Alto Hardware Manual's Fig. 7 gives its seek time: 11 ms for 1 track, 14 ms for 4, 68.4 ms for 405, from cylinder 0 to the last one") {
  CHECK(DiabloModel::MODEL_44.seekNanoseconds(1) == 11000000);
  CHECK(DiabloModel::MODEL_44.seekNanoseconds(4) == 14000000);
  CHECK(DiabloModel::MODEL_44.seekNanoseconds(405) == 68373835);
}
