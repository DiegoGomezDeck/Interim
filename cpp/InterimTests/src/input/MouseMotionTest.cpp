#include "doctest.h"

#include "input/MouseMotion.hpp"
#include "snapshot/SnapshotCopy.hpp"


static const int NO_MOTION = 0;
static const int Y_MINUS   = 1;
static const int Y_PLUS    = 2;
static const int X_MINUS   = 3;
static const int X_PLUS    = 6;
static const int READS     = 1000;

static void checkSteps(MouseMotion& mouse, const int* codes, int count) {
  int step = 0;
  for (int read = 0; read < READS; read++) {
    const int code = mouse.readMouse();
    if (code != NO_MOTION) {
      REQUIRE(step < count);
      CHECK(code == codes[step]);
      step++;
    }
  }
  CHECK(step == count);
}

static void checkStepReads(MouseMotion& mouse, int code, const int* stepReads, int steps) {
  int step = 0;
  for (int read = 0; read < READS; read++) {
    const bool isStepRead = step < steps && read == stepReads[step];
    CHECK(mouse.readMouse() == (isStepRead ? code : NO_MOTION));
    if (isStepRead) {
      step++;
    }
  }
}

TEST_CASE("MouseMotion reads MOUSE 0, no motion, until it is moved") {
  MouseMotion mouse;
  CHECK(mouse.readMouse() == NO_MOTION);
}

TEST_CASE("MouseMotion hands out a move in unit steps, as the codes of the MRT dispatch: (+3,0) steps 6, 6, 6 and (0,-2) steps 1, 1, as ContrAlto 2") {
  const int   rightSteps        = 3;
  const int   upSteps           = 2;
  const int   right[rightSteps] = { X_PLUS, X_PLUS, X_PLUS };
  const int   up[upSteps]       = { Y_MINUS, Y_MINUS };
  MouseMotion rightMouse;
  MouseMotion upMouse;
  rightMouse.move(rightSteps, 0);
  upMouse.move(0, -upSteps);
  checkSteps(rightMouse, right, rightSteps);
  checkSteps(upMouse, up, upSteps);
}

TEST_CASE("MouseMotion splits a diagonal move into X and Y steps, alternating from X, and never reads the diagonal codes, as MRT's code 5 moves Y by 2: (+2,+2) steps 6, 2, 6, 2 and (-1,+1) steps 3, 2, as ContrAlto 2") {
  const int   downRight[] = { X_PLUS, Y_PLUS, X_PLUS, Y_PLUS };
  const int   downLeft[]  = { X_MINUS, Y_PLUS };
  MouseMotion downRightMouse;
  MouseMotion downLeftMouse;
  downRightMouse.move(2, 2);
  downLeftMouse.move(-1, 1);
  checkSteps(downRightMouse, downRight, 4);
  checkSteps(downLeftMouse, downLeft, 2);
}

TEST_CASE("MouseMotion finishes the longer axis of a diagonal move alone: (+1,-3) steps 6, 1, 1, 1") {
  const int   steps[] = { X_PLUS, Y_MINUS, Y_MINUS, Y_MINUS };
  MouseMotion mouse;
  mouse.move(1, -3);
  checkSteps(mouse, steps, 4);
}

TEST_CASE("MouseMotion hands out every move, so that its steps sum to the net move: ContrAlto 2's chain (+3,0), (0,-2), (+2,+2), (-1,+1) nets (+4,+1)") {
  const int   netDX = 4;
  const int   netDY = 1;
  MouseMotion mouse;
  mouse.move(3, 0);
  mouse.move(0, -2);
  mouse.move(2, 2);
  mouse.move(-1, 1);
  int dx = 0;
  int dy = 0;
  for (int read = 0; read < READS; read++) {
    const int code = mouse.readMouse();
    dx += code == X_PLUS ? 1 : code == X_MINUS ? -1 : 0;
    dy += code == Y_PLUS ? 1 : code == Y_MINUS ? -1 : 0;
  }
  CHECK(dx == netDX);
  CHECK(dy == netDY);
}

TEST_CASE("MouseMotion finishes each move before it starts the next, as ContrAlto 2: (+1,0) then (-1,0) steps 6, 3, not their net (0,0)") {
  const int   steps[] = { X_PLUS, X_MINUS };
  MouseMotion mouse;
  mouse.move(1, 0);
  mouse.move(-1, 0);
  checkSteps(mouse, steps, 2);
}

TEST_CASE("MouseMotion hands out a move's steps only at the reads its PollRate divides, as ContrAlto 2's PollMouseBits: (+3,0), PollRate 54, steps 6 at reads 0, 54 and 108, and 0 at the others") {
  const int   stepReads[] = { 0, 54, 108 };
  MouseMotion mouse;
  mouse.move(3, 0);
  checkStepReads(mouse, X_PLUS, stepReads, 3);
}

TEST_CASE("MouseMotion counts its reads from power-on, not from the move, as ContrAlto 2's _pollCounter: (+1,0) after 5 still reads, PollRate 108, steps 6 at read 108, the 103rd after the move") {
  const int   stillReads  = 5;
  const int   stepReads[] = { 108 - stillReads };
  MouseMotion mouse;
  for (int read = 0; read < stillReads; read++) {
    mouse.readMouse();
  }
  mouse.move(1, 0);
  checkStepReads(mouse, X_PLUS, stepReads, 1);
}

TEST_CASE("MouseMotion holds a still move (0,0) until a read its PollRate of 216 divides, and the next move waits for it, as ContrAlto 2: (0,0) at read 1 and then (+1,0) step 6 at read 324, not 108") {
  const int   stepReads[] = { 324 - 1 };
  MouseMotion mouse;
  mouse.readMouse();
  mouse.move(0, 0);
  mouse.move(1, 0);
  checkStepReads(mouse, X_PLUS, stepReads, 1);
}

TEST_CASE("MouseMotion carries the turn of a diagonal move's axes over to the next move, as ContrAlto 2's _currentDirection: (+1,+2) then (+1,+1) steps 6, 2, 2, then 2, 6") {
  const int   steps[] = { X_PLUS, Y_PLUS, Y_PLUS, Y_PLUS, X_PLUS };
  MouseMotion mouse;
  mouse.move(1, 2);
  mouse.move(1, 1);
  checkSteps(mouse, steps, 5);
}

TEST_CASE("MouseMotion restored from a snapshot in the middle of a move reads on as the one saved: the move under way, the moves waiting, whose turn it is and the poll counter") {
  const int   readsBeforeSaving = 37;
  MouseMotion saved;
  MouseMotion restored;
  saved.move(5, -3);
  saved.move(-2, 7);
  saved.move(1, 1);
  for (int read = 0; read < readsBeforeSaving; read++) {
    saved.readMouse();
  }
  SnapshotCopy::copy(saved, &restored);
  for (int read = 0; read < READS; read++) {
    REQUIRE(restored.readMouse() == saved.readMouse());
  }
}
