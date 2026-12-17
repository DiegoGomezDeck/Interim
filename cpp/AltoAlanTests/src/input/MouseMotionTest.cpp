#include "doctest.h"

#include "input/MouseMotion.hpp"


static const int NO_MOTION = 0;
static const int Y_MINUS   = 1;
static const int Y_PLUS    = 2;
static const int X_MINUS   = 3;
static const int X_PLUS    = 6;

static void checkReads(MouseMotion& mouse, const int* codes, int count) {
  for (int read = 0; read < count; read++) {
    CHECK(mouse.readMouse() == codes[read]);
  }
  CHECK(mouse.readMouse() == NO_MOTION);
}

TEST_CASE("MouseMotion reads MOUSE 0, no motion, until it is moved") {
  MouseMotion mouse;
  CHECK(mouse.readMouse() == NO_MOTION);
}

TEST_CASE("MouseMotion hands out a move one unit step per read, as the codes of the MRT dispatch: (+3,0) reads 6, 6, 6 and (0,-2) reads 1, 1, as ContrAlto 2's nonzero reads") {
  const int   rightSteps        = 3;
  const int   upSteps           = 2;
  const int   right[rightSteps] = { X_PLUS, X_PLUS, X_PLUS };
  const int   up[upSteps]       = { Y_MINUS, Y_MINUS };
  MouseMotion rightMouse;
  MouseMotion upMouse;
  rightMouse.move(rightSteps, 0);
  upMouse.move(0, -upSteps);
  checkReads(rightMouse, right, rightSteps);
  checkReads(upMouse, up, upSteps);
}

TEST_CASE("MouseMotion splits a diagonal move into X and Y steps, alternating from X, and never reads the diagonal codes, as MRT's code 5 moves Y by 2: (+2,+2) reads 6, 2, 6, 2 and (-1,+1) reads 3, 2, as ContrAlto 2") {
  const int   downRight[] = { X_PLUS, Y_PLUS, X_PLUS, Y_PLUS };
  const int   downLeft[]  = { X_MINUS, Y_PLUS };
  MouseMotion downRightMouse;
  MouseMotion downLeftMouse;
  downRightMouse.move(2, 2);
  downLeftMouse.move(-1, 1);
  checkReads(downRightMouse, downRight, 4);
  checkReads(downLeftMouse, downLeft, 2);
}

TEST_CASE("MouseMotion finishes the longer axis of a diagonal move alone: (+1,-3) reads 6, 1, 1, 1") {
  const int   steps[] = { X_PLUS, Y_MINUS, Y_MINUS, Y_MINUS };
  MouseMotion mouse;
  mouse.move(1, -3);
  checkReads(mouse, steps, 4);
}

TEST_CASE("MouseMotion adds the moves not handed out yet, so that the steps it reads sum to the net move: ContrAlto 2's chain (+3,0), (0,-2), (+2,+2), (-1,+1) nets (+4,+1)") {
  const int   netDX = 4;
  const int   netDY = 1;
  MouseMotion mouse;
  mouse.move(3, 0);
  mouse.move(0, -2);
  mouse.move(2, 2);
  mouse.move(-1, 1);
  int dx = 0;
  int dy = 0;
  for (int code = mouse.readMouse(); code != NO_MOTION; code = mouse.readMouse()) {
    dx += code == X_PLUS ? 1 : code == X_MINUS ? -1 : 0;
    dy += code == Y_PLUS ? 1 : code == Y_MINUS ? -1 : 0;
  }
  CHECK(dx == netDX);
  CHECK(dy == netDY);
}
