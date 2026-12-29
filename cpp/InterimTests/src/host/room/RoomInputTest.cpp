#include "doctest.h"

#include "fakes/InputDevicesComparison.hpp"
#include "fakes/PacedInputMachineFake.hpp"
#include "fakes/RefusingMachineFake.hpp"
#include "fakes/RoomLockSpy.hpp"
#include "fakes/RoomOfOneFake.hpp"
#include "audio/NoAudioSink.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/KeySettling.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "input/PacedInput.hpp"
#include "panels/AltoKeyListener.hpp"
#include "panels/KeysetListener.hpp"
#include "room/NoRoomLock.hpp"
#include "room/RoomFocus.hpp"
#include "room/RoomInput.hpp"

#include <stdexcept>


static const int KEYBOARD_A         = 0x04;
static const int KEYBOARD_V         = 0x19;
static const int KEYBOARD_F5        = 0x3E;
static const int KEYBOARD_LEFT_GUI  = 0xE3;
static const int KEYBOARD_RIGHT_GUI = 0xE7;
static const int KEYBOARD_LEFT_ALT  = 0xE2;

TEST_CASE("RoomInput holds an Alto key down until its usage is released") {
  InputDevices  devices;
  PacedInput    paced(&devices);
  RoomOfOneFake room(&paced);
  RoomInput     input(room.focus(), room.lock());
  CHECK(input.keyDown(KEYBOARD_A));
  CHECK(paced.pacer()->isAnyKeyDown());
  CHECK(input.keyUp(KEYBOARD_A));
  CHECK_FALSE(paced.pacer()->isAnyKeyDown());
}

TEST_CASE("RoomInput holds an Alto key its listener is told is down until it is told it is up") {
  InputDevices     devices;
  PacedInput       paced(&devices);
  RoomOfOneFake    room(&paced);
  RoomInput        input(room.focus(), room.lock());
  AltoKeyListener* listener = &input;
  listener->altoKeyDown(AltoKey::BLANK_TOP);
  CHECK(paced.pacer()->isAnyKeyDown());
  listener->altoKeyUp(AltoKey::BLANK_TOP);
  CHECK_FALSE(paced.pacer()->isAnyKeyDown());
}

TEST_CASE("RoomInput holds a keyset key its listener is told is down until it is told it is up") {
  InputDevices    devices;
  InputDevices    keyDown;
  InputDevices    allUp;
  PacedInput      paced(&devices);
  RoomOfOneFake   room(&paced);
  RoomInput       input(room.focus(), room.lock());
  KeysetListener* listener = &input;
  keyDown.keysetKeyDown(KeysetKey::KEY_2);
  listener->keysetKeyDown(KeysetKey::KEY_2);
  CHECK(InputDevicesComparison::buttonsReadAlike(devices, keyDown));
  paced.elapse((int) InputPacer::KEYSET_KEY_HOLD_CYCLES);
  listener->keysetKeyUp(KeysetKey::KEY_2);
  paced.elapse((int) InputPacer::KEYSET_KEY_HOLD_CYCLES);
  CHECK(InputDevicesComparison::buttonsReadAlike(devices, allUp));
}

TEST_CASE("RoomInput takes the keyset keys") {
  InputDevices  devices;
  PacedInput    paced(&devices);
  RoomOfOneFake room(&paced);
  RoomInput     input(room.focus(), room.lock());
  CHECK(input.keyDown(KEYBOARD_F5));
  CHECK(input.keyUp(KEYBOARD_F5));
}

TEST_CASE("RoomInput leaves the keys the Alto lacks to the system") {
  InputDevices  devices;
  PacedInput    paced(&devices);
  RoomOfOneFake room(&paced);
  RoomInput     input(room.focus(), room.lock());
  CHECK_FALSE(input.keyDown(KEYBOARD_LEFT_GUI));
  CHECK_FALSE(input.keyUp(KEYBOARD_LEFT_GUI));
}

TEST_CASE("RoomInput leaves the keys pressed while Command is held to the system for its shortcuts") {
  InputDevices  devices;
  PacedInput    paced(&devices);
  RoomOfOneFake room(&paced);
  RoomInput     input(room.focus(), room.lock());
  input.keyDown(KEYBOARD_RIGHT_GUI);
  CHECK_FALSE(input.keyDown(KEYBOARD_V));
  CHECK_FALSE(paced.pacer()->isAnyKeyDown());
  input.keyUp(KEYBOARD_RIGHT_GUI);
  CHECK(input.keyDown(KEYBOARD_V));
}

TEST_CASE("RoomInput releases the keys and buttons held at once") {
  InputDevices  devices;
  InputDevices  allUp;
  PacedInput    paced(&devices);
  RoomOfOneFake room(&paced);
  RoomInput     input(room.focus(), room.lock());
  input.mouseButtonDown(MouseButton::RED);
  input.keyDown(KEYBOARD_A);
  input.releaseAll();
  CHECK_FALSE(paced.pacer()->isAnyKeyDown());
  paced.elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  paced.elapse((int) KeySettling::SETTLED_CYCLES);
  paced.elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  CHECK(InputDevicesComparison::buttonsReadAlike(devices, allUp));
}

TEST_CASE("RoomInput forgets the Command and the Option held when it releases all") {
  InputDevices  devices;
  InputDevices  redDown;
  PacedInput    paced(&devices);
  RoomOfOneFake room(&paced);
  RoomInput     input(room.focus(), room.lock());
  redDown.mouseButtonDown(MouseButton::RED);
  input.keyDown(KEYBOARD_LEFT_GUI);
  input.keyDown(KEYBOARD_LEFT_ALT);
  input.releaseAll();
  input.leftButtonDown();
  CHECK(InputDevicesComparison::buttonsReadAlike(devices, redDown));
  CHECK(input.keyDown(KEYBOARD_A));
}

TEST_CASE("RoomInput types the pasted text on the Alto through its pacer") {
  InputDevices  devices;
  InputDevices  expected;
  PacedInput    paced(&devices);
  RoomOfOneFake room(&paced);
  RoomInput     input(room.focus(), room.lock());
  input.paste("a");
  paced.elapse((int) InputPacer::HOLD_CYCLES);
  expected.keyDown(AltoKey::A);
  CHECK(InputDevicesComparison::keyboardsReadAlike(devices, expected));
}

TEST_CASE("RoomInput presses the Alto key on the Alto its room focuses when the key comes, not on the one it focused when the input was made") {
  InputDevices          firstDevices;
  PacedInput            firstPaced(&firstDevices);
  PacedInputMachineFake first(&firstPaced);
  InputDevices          secondDevices;
  PacedInput            secondPaced(&secondDevices);
  PacedInputMachineFake second(&secondPaced);
  NoAudioSink           silence;
  RoomFocus             focus({ &first, &second }, &silence);
  NoRoomLock            lock;
  RoomInput             input(&focus, &lock);
  focus.focus(1);
  CHECK(input.keyDown(KEYBOARD_A));
  CHECK(secondPaced.pacer()->isAnyKeyDown());
  CHECK_FALSE(firstPaced.pacer()->isAnyKeyDown());
}

TEST_CASE("RoomInput gives the focused Alto its keys, buttons, motion and pastes with the room locked, so the thread of its lane steps it with none half-made") {
  InputDevices  devices;
  PacedInput    paced(&devices);
  RoomOfOneFake room(&paced);
  RoomLockSpy   lock;
  RoomInput     input(room.focus(), &lock);
  input.keyDown(KEYBOARD_A);
  input.keyUp(KEYBOARD_A);
  input.leftButtonDown();
  input.leftButtonUp();
  input.mouseMoved(3, 4);
  input.handOverMotion();
  input.paste("a");
  input.releaseAll();
  CHECK(lock.locks() == 7);
  CHECK_FALSE(lock.isLocked());
}

TEST_CASE("RoomInput leaves the room unlocked when the Alto refuses a key") {
  RefusingMachineFake machine;
  NoAudioSink         speaker;
  RoomFocus           focus({ &machine }, &speaker);
  RoomLockSpy         lock;
  RoomInput           input(&focus, &lock);
  focus.focus(0);
  CHECK_THROWS_AS(input.keyDown(KEYBOARD_A), std::runtime_error);
  CHECK(lock.locks() == 1);
  CHECK_FALSE(lock.isLocked());
}

static void checkButton(int button, MouseButton pressed) {
  InputDevices  devices;
  InputDevices  down;
  InputDevices  allUp;
  PacedInput    paced(&devices);
  RoomOfOneFake room(&paced);
  RoomInput     input(room.focus(), room.lock());
  down.mouseButtonDown(pressed);
  input.buttonDown(button);
  CHECK(InputDevicesComparison::buttonsReadAlike(devices, down));
  paced.elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  input.buttonUp(button);
  paced.elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  CHECK(InputDevicesComparison::buttonsReadAlike(devices, allUp));
}

TEST_CASE("RoomInput presses the Alto's red, yellow and blue buttons with the main, auxiliary and secondary ones of the host's mouse") {
  checkButton(0, MouseButton::RED);
  checkButton(1, MouseButton::YELLOW);
  checkButton(2, MouseButton::BLUE);
}

TEST_CASE("RoomInput presses the yellow button with the main one while Option is held, and releases it though Option is up by then") {
  InputDevices  devices;
  InputDevices  yellowDown;
  InputDevices  allUp;
  PacedInput    paced(&devices);
  RoomOfOneFake room(&paced);
  RoomInput     input(room.focus(), room.lock());
  yellowDown.mouseButtonDown(MouseButton::YELLOW);
  input.keyDown(KEYBOARD_LEFT_ALT);
  input.buttonDown(0);
  CHECK(InputDevicesComparison::buttonsReadAlike(devices, yellowDown));
  input.keyUp(KEYBOARD_LEFT_ALT);
  paced.elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  input.buttonUp(0);
  paced.elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  CHECK(InputDevicesComparison::buttonsReadAlike(devices, allUp));
}

TEST_CASE("RoomInput leaves the buttons that the Alto's mouse lacks to the system") {
  InputDevices  devices;
  InputDevices  allUp;
  PacedInput    paced(&devices);
  RoomOfOneFake room(&paced);
  RoomInput     input(room.focus(), room.lock());
  input.buttonDown(3);
  CHECK(InputDevicesComparison::buttonsReadAlike(devices, allUp));
  input.buttonUp(3);
  CHECK(InputDevicesComparison::buttonsReadAlike(devices, allUp));
}
