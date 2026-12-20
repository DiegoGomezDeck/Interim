#include "doctest.h"

#include "input/AIMMouse.hpp"
#include "snapshot/SnapshotCopy.hpp"


static const int NO_MOTION = 0;
static const int Y_MINUS   = 1;
static const int Y_PLUS    = 2;
static const int X_MINUS   = 3;
static const int X_PLUS    = 6;

TEST_CASE("AIMMouse reads 0, no motion, while its encoders stand still from power-on") {
  AIMMouse mouse;
  CHECK(mouse.readMouse() == NO_MOTION);
  CHECK(mouse.readMouse() == NO_MOTION);
}

TEST_CASE("AIMMouse reads one count of either encoder either way once, as MADR.A32 gives it, and then 0, the lines being latched as the previous ones at that read (217173G AIM sheet 9, u45a)") {
  const int dxs[]   = { 1, -1, 0, 0 };
  const int dys[]   = { 0, 0, 1, -1 };
  const int codes[] = { X_PLUS, X_MINUS, Y_PLUS, Y_MINUS };
  for (int index = 0; index < 4; index++) {
    AIMMouse mouse;
    mouse.move(dxs[index], dys[index]);
    CHECK(mouse.readMouse() == codes[index]);
    CHECK(mouse.readMouse() == NO_MOTION);
  }
}

TEST_CASE("AIMMouse reads a count at every read through a whole quadrature cycle of an encoder, four counts, and on, one way and back") {
  AIMMouse mouse;
  for (int count = 0; count < 6; count++) {
    mouse.move(1, 0);
    CHECK(mouse.readMouse() == X_PLUS);
  }
  for (int count = 0; count < 6; count++) {
    mouse.move(0, -1);
    CHECK(mouse.readMouse() == Y_MINUS);
  }
  for (int count = 0; count < 6; count++) {
    mouse.move(-1, 0);
    CHECK(mouse.readMouse() == X_MINUS);
  }
}

TEST_CASE("AIMMouse reads X and Y together when both encoders turned a count since the previous read, the diagonal codes 8, 5, 7 and 4 of MADR.A32 (ContrAlto 2 hands out one axis at a time)") {
  const int dxs[]   = { 1, -1, 1, -1 };
  const int dys[]   = { 1, 1, -1, -1 };
  const int codes[] = { 8, 5, 7, 4 };
  for (int index = 0; index < 4; index++) {
    AIMMouse mouse;
    mouse.move(dxs[index], dys[index]);
    CHECK(mouse.readMouse() == codes[index]);
    CHECK(mouse.readMouse() == NO_MOTION);
  }
}

TEST_CASE("AIMMouse loses the counts of an encoder that turned two counts between two reads, and reads three counts as one the other way, as MADR.A32 decodes the lines") {
  AIMMouse twoCounts;
  AIMMouse threeCounts;
  twoCounts.move(2, 0);
  threeCounts.move(0, 3);
  CHECK(twoCounts.readMouse() == NO_MOTION);
  CHECK(threeCounts.readMouse() == Y_MINUS);
}

TEST_CASE("AIMMouse reads 0 when an encoder turned a count and back between two reads") {
  AIMMouse mouse;
  mouse.move(1, -1);
  mouse.move(-1, 1);
  CHECK(mouse.readMouse() == NO_MOTION);
}

TEST_CASE("AIMMouse restored from a snapshot reads the motion the one saved reads, as it is saved with the phases of its encoders and the lines latched at the last MOUSE read (217173G AIM sheet 9, u45a)") {
  AIMMouse saved;
  AIMMouse restored;
  saved.move(1, 0);
  saved.readMouse();
  saved.move(0, 1);
  SnapshotCopy::copy(saved, &restored);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  CHECK(restored.readMouse() == Y_PLUS);
  CHECK(saved.readMouse() == Y_PLUS);
  CHECK(restored.readMouse() == NO_MOTION);
}
