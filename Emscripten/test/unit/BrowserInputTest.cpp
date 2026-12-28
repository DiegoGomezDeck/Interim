#include "doctest.h"

#include "BrowserInput.hpp"
#include "audio/NoAudioSink.hpp"
#include "fakes/FocusableMachineSpy.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/MouseButton.hpp"
#include "input/MouseEventButtons.hpp"
#include "input/Trackpad.hpp"
#include "panels/PagePoint.hpp"
#include "room/RoomFocus.hpp"


static const int  UTILIN        = 0177030;
static const int  INPUT_WORDS   = 8;
static const bool APPLE         = true;
static const bool NOT_APPLE     = false;
static const bool NO_OPTION_KEY = false;
static const int  WHEEL_BUTTON  = 1;
static const int  BACK_BUTTON   = 3;
static const int  FINGER        = 7;
static const int  SECOND_FINGER = 8;

static const double    BEGAN = 1000;
static const double    LATE  = BEGAN + Trackpad::TAP_MILLIS + 1;
static const PagePoint PLACE(100, 200);

static bool readsAs(const FocusableMachineSpy& machine, const InputDevices& expected) {
  for (int word = 0; word < INPUT_WORDS; word++) {
    if (machine.devices().read(UTILIN + word) != expected.read(UTILIN + word)) {
      return false;
    }
  }
  return true;
}

static bool isTouched(const FocusableMachineSpy& machine) {
  return !readsAs(machine, InputDevices());
}

static void letEveryChangeThrough(FocusableMachineSpy& machine) {
  while (machine.input()->pacer()->hasWaitingChanges()) {
    machine.input()->elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  }
}

TEST_CASE("BrowserInput presses and releases the Alto key of a keyboard code on the Alto its room focuses, and takes the event") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  NoAudioSink         speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  BrowserInput        input(&focus, NOT_APPLE);
  focus.focus(1);
  CHECK(input.keyDown("KeyA"));
  CHECK(isTouched(second));
  CHECK_FALSE(isTouched(first));
  CHECK(input.keyUp("KeyA"));
}

TEST_CASE("BrowserInput presses the keyset key of a keyboard code, and leaves a code that is neither to the browser") {
  FocusableMachineSpy only;
  NoAudioSink         speaker;
  RoomFocus           focus({ &only }, &speaker);
  BrowserInput        input(&focus, NOT_APPLE);
  focus.focus(0);
  CHECK(input.keyDown("F6"));
  CHECK(isTouched(only));
  CHECK_FALSE(input.keyDown("PrintScreen"));
  CHECK_FALSE(input.keyUp("PrintScreen"));
}

TEST_CASE("BrowserInput presses and releases a mouse button of the browser on the focused Alto, and leaves the others to the browser") {
  FocusableMachineSpy only;
  NoAudioSink         speaker;
  RoomFocus           focus({ &only }, &speaker);
  BrowserInput        input(&focus, NOT_APPLE);
  focus.focus(0);
  CHECK(input.mouseDown(MouseEventButtons::MAIN, NO_OPTION_KEY));
  CHECK(isTouched(only));
  CHECK(input.mouseUp(MouseEventButtons::MAIN));
  CHECK(input.mouseDown(WHEEL_BUTTON, NO_OPTION_KEY));
  CHECK_FALSE(input.mouseDown(BACK_BUTTON, NO_OPTION_KEY));
  CHECK_FALSE(input.mouseUp(BACK_BUTTON));
}

TEST_CASE("BrowserInput hands a mouse move to the focused Alto's MouseHand") {
  FocusableMachineSpy only;
  NoAudioSink         speaker;
  RoomFocus           focus({ &only }, &speaker);
  BrowserInput        input(&focus, NOT_APPLE);
  focus.focus(0);
  input.mouseMoved(3, -2);
  CHECK(only.input()->mouseHand()->isMoving());
}

TEST_CASE("BrowserInput clicks RED on the focused Alto for a tap of a finger, held as long as any click") {
  FocusableMachineSpy only;
  NoAudioSink         speaker;
  RoomFocus           focus({ &only }, &speaker);
  BrowserInput        input(&focus, NOT_APPLE);
  focus.focus(0);
  InputDevices        expected;
  input.touchBegan(FINGER, PLACE, BEGAN);
  CHECK_FALSE(isTouched(only));
  input.touchEnded(FINGER, BEGAN);
  expected.mouseButtonDown(MouseButton::RED);
  CHECK(only.devices().read(UTILIN) == expected.read(UTILIN));
  only.input()->elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  CHECK_FALSE(isTouched(only));
}

TEST_CASE("BrowserInput clicks BLUE on the focused Alto for a tap of two fingers, and no other button") {
  FocusableMachineSpy only;
  NoAudioSink         speaker;
  RoomFocus           focus({ &only }, &speaker);
  BrowserInput        input(&focus, NOT_APPLE);
  focus.focus(0);
  InputDevices        expected;
  input.touchBegan(FINGER, PLACE, BEGAN);
  input.touchBegan(SECOND_FINGER, PLACE, BEGAN);
  input.touchEnded(FINGER, BEGAN);
  input.touchEnded(SECOND_FINGER, BEGAN);
  expected.mouseButtonDown(MouseButton::BLUE);
  CHECK(only.devices().read(UTILIN) == expected.read(UTILIN));
  only.input()->elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  CHECK_FALSE(isTouched(only));
}

TEST_CASE("BrowserInput keeps RED down for a tap of a finger while the page's RED button is held") {
  FocusableMachineSpy only;
  NoAudioSink         speaker;
  RoomFocus           focus({ &only }, &speaker);
  BrowserInput        input(&focus, NOT_APPLE);
  focus.focus(0);
  InputDevices        expected;
  expected.mouseButtonDown(MouseButton::RED);
  input.mouseDown(MouseEventButtons::MAIN, NO_OPTION_KEY);
  input.touchBegan(FINGER, PLACE, BEGAN);
  input.touchEnded(FINGER, BEGAN);
  only.input()->elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  CHECK(only.devices().read(UTILIN) == expected.read(UTILIN));
  input.mouseUp(MouseEventButtons::MAIN);
  CHECK_FALSE(isTouched(only));
}

TEST_CASE("BrowserInput hands a drag of a finger to the focused Alto's MouseHand, and clicks nothing") {
  FocusableMachineSpy only;
  NoAudioSink         speaker;
  RoomFocus           focus({ &only }, &speaker);
  BrowserInput        input(&focus, NOT_APPLE);
  focus.focus(0);
  input.touchBegan(FINGER, PLACE, BEGAN);
  input.touchMoved(FINGER, PLACE, LATE);
  CHECK_FALSE(only.input()->mouseHand()->isMoving());
  input.touchMoved(FINGER, PagePoint(103, 198), LATE);
  CHECK(only.input()->mouseHand()->isMoving());
  input.touchEnded(FINGER, LATE);
  CHECK_FALSE(isTouched(only));
}

TEST_CASE("BrowserInput clicks nothing for a touch the browser cancels") {
  FocusableMachineSpy only;
  NoAudioSink         speaker;
  RoomFocus           focus({ &only }, &speaker);
  BrowserInput        input(&focus, NOT_APPLE);
  focus.focus(0);
  input.touchBegan(FINGER, PLACE, BEGAN);
  input.touchCancelled(FINGER);
  input.touchEnded(FINGER, BEGAN);
  CHECK_FALSE(isTouched(only));
}

TEST_CASE("BrowserInput releases every key and mouse button held on the focused Alto when the page loses the host's input") {
  FocusableMachineSpy only;
  NoAudioSink         speaker;
  RoomFocus           focus({ &only }, &speaker);
  BrowserInput        input(&focus, NOT_APPLE);
  focus.focus(0);
  input.keyDown("KeyA");
  input.keyDown("F6");
  input.mouseDown(MouseEventButtons::MAIN, NO_OPTION_KEY);
  input.releaseAll();
  letEveryChangeThrough(only);
  CHECK_FALSE(isTouched(only));
}

TEST_CASE("BrowserInput releases the Shift and Ctrl keys of the focused Alto that an event says are up, as when they were let go out of the page, and keeps the ones it says are down") {
  FocusableMachineSpy only;
  NoAudioSink         speaker;
  RoomFocus           focus({ &only }, &speaker);
  BrowserInput        input(&focus, NOT_APPLE);
  focus.focus(0);
  InputDevices        ctrlDown;
  ctrlDown.keyDown(AltoKey::CTRL);
  input.keyDown("ShiftLeft");
  input.keyDown("ShiftRight");
  input.keyDown("ControlLeft");
  input.modifiersSeen(false, true);
  letEveryChangeThrough(only);
  CHECK(readsAs(only, ctrlDown));
  input.modifiersSeen(false, false);
  letEveryChangeThrough(only);
  CHECK_FALSE(isTouched(only));
}

TEST_CASE("BrowserInput types a pasted text on the focused Alto") {
  FocusableMachineSpy only;
  NoAudioSink         speaker;
  RoomFocus           focus({ &only }, &speaker);
  BrowserInput        input(&focus, NOT_APPLE);
  focus.focus(0);
  input.paste("Hi");
  only.input()->elapse(1);
  CHECK(only.input()->pacer()->hasWaitingChanges());
}

TEST_CASE("BrowserInput tells the paste shortcut of the platform, Cmd+V on an Apple one and Ctrl+V elsewhere, which it leaves to the browser's paste") {
  FocusableMachineSpy only;
  NoAudioSink         speaker;
  RoomFocus           focus({ &only }, &speaker);
  focus.focus(0);
  const BrowserInput  apple(&focus, APPLE);
  const BrowserInput  other(&focus, NOT_APPLE);
  CHECK(apple.isPaste("v", false, true));
  CHECK_FALSE(apple.isPaste("v", true, false));
  CHECK(other.isPaste("v", true, false));
}
