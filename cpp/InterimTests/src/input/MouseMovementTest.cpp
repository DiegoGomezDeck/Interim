#include "doctest.h"

#include "input/MouseMovement.hpp"
#include "snapshot/SnapshotCopy.hpp"


static int pollRate(int dx, int dy) {
  MouseMovement movement;
  movement.start(dx, dy);
  return movement.pollRate();
}

TEST_CASE("MouseMovement's PollRate is ContrAlto 2's (13000 / 60) / (distance + 1) reads, truncated: (+3,0) 54, (0,-2) 72, (+8,+10) 15, (-1,+1) 89, (0,0) 216") {
  CHECK(pollRate(3, 0) == 54);
  CHECK(pollRate(0, -2) == 72);
  CHECK(pollRate(8, 10) == 15);
  CHECK(pollRate(-1, 1) == 89);
  CHECK(pollRate(0, 0) == 216);
}

TEST_CASE("MouseMovement's PollRate is 1 read at least, as ContrAlto 2's: (+300,0) and (-200,-200) 1") {
  CHECK(pollRate(300, 0) == 1);
  CHECK(pollRate(-200, -200) == 1);
}

TEST_CASE("MouseMovement's PollRate is 1 read for a move too long to square in an int: (+100000,-100000)") {
  CHECK(pollRate(100000, -100000) == 1);
}

TEST_CASE("MouseMovement restored from a snapshot steps on as the one saved: the steps left in X and Y, their directions and the PollRate") {
  MouseMovement saved;
  MouseMovement restored;
  saved.start(8, -10);
  saved.stepX();
  saved.stepY();
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.pollRate() == saved.pollRate());
  while (!saved.isDone()) {
    REQUIRE(!restored.isDone());
    CHECK(restored.isDiagonal() == saved.isDiagonal());
    CHECK(restored.movesX() == saved.movesX());
    CHECK(restored.movesY() == saved.movesY());
    if (saved.movesX()) {
      CHECK(restored.stepX() == saved.stepX());
    }
    if (saved.movesY()) {
      CHECK(restored.stepY() == saved.stepY());
    }
  }
  CHECK(restored.isDone());
}
