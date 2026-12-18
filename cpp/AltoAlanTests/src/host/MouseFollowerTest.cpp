#include "doctest.h"

#include "MouseFollower.hpp"
#include "MouseLocation.hpp"
#include "PacedInput.hpp"
#include "fakes/IOAreaFake.hpp"
#include "fakes/MouseMicrocodeFake.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"


static const int FRAME_POLLS = 400;

class FollowedMouse {
private:
  IOAreaFake    _ioArea;
  XMMainMemory  _mainMemory;
  InputDevices  _devices;
  PacedInput    _input;

public:
  const MouseLocation location;
  MouseMicrocodeFake  microcode;
  MouseFollower       follower;

  FollowedMouse() :
    _ioArea(),
    _mainMemory(&_ioArea),
    _devices(),
    _input(&_devices),
    location(&_mainMemory),
    microcode(_devices.mouse(), &_mainMemory),
    follower(&location, &_input)
  {
  }

  void runFrame(int polls) {
    follower.step();
    microcode.poll(polls);
  }

};

static void checkIsAt(const FollowedMouse& mouse, int x, int y) {
  CHECK(mouse.location.x() == x);
  CHECK(mouse.location.y() == y);
}

TEST_CASE("MouseFollower leaves the Alto's mouse still until it has a point to follow") {
  FollowedMouse mouse;
  mouse.runFrame(FRAME_POLLS);
  CHECK(mouse.microcode.steps == 0);
}

TEST_CASE("MouseFollower moves the Alto's mouse to the point in a frame: (100, 150), then back to (20, 30)") {
  FollowedMouse mouse;
  mouse.follower.follow(100, 150);
  mouse.runFrame(FRAME_POLLS);
  checkIsAt(mouse, 100, 150);
  mouse.follower.follow(20, 30);
  mouse.runFrame(FRAME_POLLS);
  checkIsAt(mouse, 20, 30);
}

TEST_CASE("MouseFollower sends no move while the Alto is still taking the last one, so it never passes the point: (500, 0) at 100 polls a frame") {
  FollowedMouse mouse;
  mouse.follower.follow(500, 0);
  for (int frame = 0; frame < 20; frame++) {
    mouse.runFrame(100);
  }
  checkIsAt(mouse, 500, 0);
  CHECK(mouse.microcode.steps == 500);
}

TEST_CASE("MouseFollower goes for the last point it was given once the Alto has taken a move to an earlier one: (300, 0), then (310, 40) on the way") {
  FollowedMouse mouse;
  mouse.follower.follow(300, 0);
  mouse.runFrame(100);
  mouse.follower.follow(310, 40);
  for (int frame = 0; frame < 10; frame++) {
    mouse.runFrame(FRAME_POLLS);
  }
  checkIsAt(mouse, 310, 40);
}

TEST_CASE("MouseFollower gives up a point the program keeps the mouse from, as the Executive stops it at x 590, and follows the next one") {
  FollowedMouse mouse;
  mouse.microcode.maxX = 590;
  mouse.follower.follow(605, 0);
  for (int frame = 0; frame < 20; frame++) {
    mouse.runFrame(FRAME_POLLS);
  }
  const int steps = mouse.microcode.steps;
  for (int frame = 0; frame < 20; frame++) {
    mouse.runFrame(FRAME_POLLS);
  }
  CHECK(mouse.microcode.steps == steps);
  checkIsAt(mouse, 590, 0);
  mouse.follower.follow(400, 0);
  mouse.runFrame(FRAME_POLLS);
  checkIsAt(mouse, 400, 0);
}

TEST_CASE("MouseFollower leaves the mouse where something else moves it after it arrived, until it has another point") {
  FollowedMouse mouse;
  mouse.follower.follow(100, 100);
  mouse.runFrame(FRAME_POLLS);
  mouse.runFrame(FRAME_POLLS);
  const int steps = mouse.microcode.steps;
  mouse.microcode.maxX = 50;
  for (int frame = 0; frame < 5; frame++) {
    mouse.runFrame(FRAME_POLLS);
  }
  checkIsAt(mouse, 50, 100);
  CHECK(mouse.microcode.steps == steps);
}
