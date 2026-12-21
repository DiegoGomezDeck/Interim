#include "doctest.h"

#include "BrowserInput.hpp"
#include "audio/NoAudioSink.hpp"
#include "fakes/FocusableMachineSpy.hpp"
#include "input/InputDevices.hpp"
#include "input/MouseEventButtons.hpp"
#include "room/RoomFocus.hpp"


static const int  UTILIN        = 0177030;
static const int  INPUT_WORDS   = 8;
static const bool APPLE         = true;
static const bool NOT_APPLE     = false;
static const bool NO_OPTION_KEY = false;
static const int  WHEEL_BUTTON  = 1;
static const int  BACK_BUTTON   = 3;

static bool isTouched(const FocusableMachineSpy& machine) {
  const InputDevices idle;
  for (int word = 0; word < INPUT_WORDS; word++) {
    if (machine.devices().read(UTILIN + word) != idle.read(UTILIN + word)) {
      return true;
    }
  }
  return false;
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
  input.mouseMoved(3, -2);
  CHECK(only.input()->mouseHand()->isMoving());
}

TEST_CASE("BrowserInput types a pasted text on the focused Alto") {
  FocusableMachineSpy only;
  NoAudioSink         speaker;
  RoomFocus           focus({ &only }, &speaker);
  BrowserInput        input(&focus, NOT_APPLE);
  input.paste("Hi");
  only.input()->elapse(1);
  CHECK(only.input()->pacer()->hasWaitingChanges());
}

TEST_CASE("BrowserInput tells the paste shortcut of the platform, Cmd+V on an Apple one and Ctrl+V elsewhere, which it leaves to the browser's paste") {
  FocusableMachineSpy only;
  NoAudioSink         speaker;
  RoomFocus           focus({ &only }, &speaker);
  const BrowserInput  apple(&focus, APPLE);
  const BrowserInput  other(&focus, NOT_APPLE);
  CHECK(apple.isPaste("v", false, true));
  CHECK_FALSE(apple.isPaste("v", true, false));
  CHECK(other.isPaste("v", true, false));
}
