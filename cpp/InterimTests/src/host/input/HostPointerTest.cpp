#include "doctest.h"

#include "fakes/FollowedMouse.hpp"
#include "input/HostPointer.hpp"


static const int FRAME_POLLS = 2000;
static const int WIDTH       = 606;
static const int HEIGHT      = 808;

class PointedMouse {
private:
  FollowedMouse _mouse;
  HostPointer   _pointer;

public:
  PointedMouse() :
    _mouse(),
    _pointer(&_mouse.location, &_mouse.follower, WIDTH, HEIGHT)
  {
  }

  void pointAt(int x, int y) {
    _pointer.moveTo(x, y);
    runFrame();
  }

  void dragWithAFingerBy(int dx, int dy) {
    _pointer.yieldMouse();
    _mouse.dragBy(dx, dy);
    runFrame();
  }

  void runFrame() {
    _mouse.runFrame(FRAME_POLLS);
  }

  void checkIsAt(int x, int y) const {
    CHECK(_mouse.location.x() == x);
    CHECK(_mouse.location.y() == y);
  }

};

TEST_CASE("HostPointer keeps the Alto's mouse under it, from the first point it is moved to") {
  PointedMouse mouse;
  mouse.pointAt(100, 150);
  mouse.checkIsAt(100, 150);
  mouse.pointAt(605, 807);
  mouse.checkIsAt(605, 807);
  mouse.pointAt(20, 30);
  mouse.checkIsAt(20, 30);
}

TEST_CASE("HostPointer lets a finger drag the Alto's mouse away from it and does not pull it back while still") {
  PointedMouse mouse;
  mouse.pointAt(100, 150);
  mouse.dragWithAFingerBy(200, 100);
  mouse.checkIsAt(300, 250);
  mouse.pointAt(100, 150);
  mouse.runFrame();
  mouse.checkIsAt(300, 250);
}

TEST_CASE("HostPointer moves the Alto's mouse on from where a finger left it, with no jump") {
  PointedMouse mouse;
  mouse.pointAt(303, 404);
  mouse.dragWithAFingerBy(100, 0);
  mouse.checkIsAt(403, 404);
  mouse.pointAt(302, 404);
  mouse.checkIsAt(402, 404);
}

TEST_CASE("HostPointer reaches every edge of the screen after a finger dragged the Alto's mouse away from it, and is over it again there") {
  PointedMouse mouse;
  mouse.pointAt(303, 404);
  mouse.dragWithAFingerBy(100, -200);
  mouse.pointAt(605, 807);
  mouse.checkIsAt(605, 807);
  mouse.pointAt(500, 700);
  mouse.checkIsAt(500, 700);
  mouse.dragWithAFingerBy(50, 50);
  mouse.pointAt(0, 0);
  mouse.checkIsAt(0, 0);
}

TEST_CASE("HostPointer yields the mouse in the middle of its move: the finger's drag starts where the mouse is") {
  PointedMouse mouse;
  mouse.pointAt(100, 150);
  mouse.dragWithAFingerBy(10, 10);
  mouse.dragWithAFingerBy(10, 10);
  mouse.checkIsAt(120, 170);
}
