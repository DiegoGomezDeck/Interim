#include "doctest.h"

#include "fakes/InputDevicesComparison.hpp"
#include "fakes/RoomOfOneFake.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/MouseButton.hpp"
#include "input/PacedInput.hpp"
#include "room/RoomInput.hpp"


static const int KEYBOARD_LEFT_ALT = 0xE2;

static void holdOn(PacedInput* paced) {
  paced->elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
}

TEST_CASE("RoomInput moves the Alto mouse") {
  InputDevices  expected;
  PacedInput    expectedPaced(&expected);
  InputDevices  devices;
  PacedInput    paced(&devices);
  RoomOfOneFake room(&paced);
  RoomInput     input(room.focus(), room.lock());
  expectedPaced.mouseMoved(3, -2);
  input.mouseMoved(3, -2);
  input.handOverMotion();
  CHECK(InputDevicesComparison::motion(&paced, &devices) == InputDevicesComparison::motion(&expectedPaced, &expected));
}

TEST_CASE("RoomInput carries the fractions of a point to the next move") {
  InputDevices  expected;
  PacedInput    expectedPaced(&expected);
  InputDevices  devices;
  PacedInput    paced(&devices);
  RoomOfOneFake room(&paced);
  RoomInput     input(room.focus(), room.lock());
  expectedPaced.mouseMoved(1, -1);
  input.mouseMoved(0.5, -0.5);
  input.handOverMotion();
  input.mouseMoved(0.5, -0.5);
  input.handOverMotion();
  CHECK(InputDevicesComparison::motion(&paced, &devices) == InputDevicesComparison::motion(&expectedPaced, &expected));
}

TEST_CASE("RoomInput hands over the moves of a frame as one, because a mouse sends them faster than the Alto takes them") {
  InputDevices  expected;
  PacedInput    expectedPaced(&expected);
  InputDevices  devices;
  PacedInput    paced(&devices);
  RoomOfOneFake room(&paced);
  RoomInput     input(room.focus(), room.lock());
  expectedPaced.mouseMoved(5, 3);
  for (int move = 0; move < 5; move++) {
    input.mouseMoved(1, 0.6);
  }
  input.handOverMotion();
  CHECK(InputDevicesComparison::motion(&paced, &devices) == InputDevicesComparison::motion(&expectedPaced, &expected));
}

TEST_CASE("RoomInput presses and releases a mouse button") {
  const InputDevices idle;
  InputDevices       blueDown;
  InputDevices       devices;
  PacedInput         paced(&devices);
  RoomOfOneFake      room(&paced);
  RoomInput          input(room.focus(), room.lock());
  blueDown.mouseButtonDown(MouseButton::BLUE);
  input.mouseButtonDown(MouseButton::BLUE);
  CHECK(InputDevicesComparison::buttonsReadAlike(devices, blueDown));
  holdOn(&paced);
  input.mouseButtonUp(MouseButton::BLUE);
  CHECK(InputDevicesComparison::buttonsReadAlike(devices, idle));
}

TEST_CASE("RoomInput presses RED with the left button") {
  InputDevices  redDown;
  InputDevices  devices;
  PacedInput    paced(&devices);
  RoomOfOneFake room(&paced);
  RoomInput     input(room.focus(), room.lock());
  redDown.mouseButtonDown(MouseButton::RED);
  input.leftButtonDown();
  CHECK(InputDevicesComparison::buttonsReadAlike(devices, redDown));
}

TEST_CASE("RoomInput presses YELLOW with the left button while Option is down, and releases YELLOW even if Option is released first") {
  const InputDevices idle;
  InputDevices       yellowDown;
  InputDevices       devices;
  PacedInput         paced(&devices);
  RoomOfOneFake      room(&paced);
  RoomInput          input(room.focus(), room.lock());
  yellowDown.mouseButtonDown(MouseButton::YELLOW);
  CHECK_FALSE(input.keyDown(KEYBOARD_LEFT_ALT));
  input.leftButtonDown();
  CHECK(InputDevicesComparison::buttonsReadAlike(devices, yellowDown));
  holdOn(&paced);
  CHECK_FALSE(input.keyUp(KEYBOARD_LEFT_ALT));
  input.leftButtonUp();
  CHECK(InputDevicesComparison::buttonsReadAlike(devices, idle));
}
