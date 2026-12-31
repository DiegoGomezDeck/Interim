#include "doctest.h"

#include "fakes/AudioSinkSpy.hpp"
#include "fakes/FocusableMachineSpy.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "room/RoomFocus.hpp"

#include <vector>


static const int UTILIN      = 0177030;
static const int INPUT_WORDS = 8;
static const int HOLD        = (int) InputPacer::HOLD_CYCLES;
static const int BUTTON_HOLD = (int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES;

static std::vector<unsigned short> inputWordsOf(const InputDevices& devices) {
  std::vector<unsigned short> words;
  for (int word = 0; word < INPUT_WORDS; word++) {
    words.push_back(devices.read(UTILIN + word));
  }
  return words;
}

static bool isIdle(FocusableMachineSpy* machine) {
  const InputDevices idle;
  const bool         stillMouse = !machine->input()->mouseHand()->isMoving();
  machine->input()->elapse(HOLD);
  return stillMouse && inputWordsOf(machine->devices()) == inputWordsOf(idle);
}

static bool keepsNothingDown(FocusableMachineSpy* machine) {
  const InputDevices idle;
  while (machine->input()->pacer()->hasWaitingChanges()) {
    machine->input()->elapse(BUTTON_HOLD);
  }
  return inputWordsOf(machine->devices()) == inputWordsOf(idle);
}

static void typeInto(RoomFocus* focus) {
  focus->input()->pacer()->keyDown(AltoKey::A);
  focus->input()->pacer()->keysetKeyDown(KeysetKey::KEY_0);
  focus->input()->pacer()->mouseButtonDown(MouseButton::RED);
  focus->input()->mouseMoved(3, -2);
  focus->input()->paste("Hi");
}

TEST_CASE("RoomFocus starts a room of two Altos in the overview, where no Alto takes the host's keys, keyset, mouse or pasted text, nor is heard") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  typeInto(&focus);
  CHECK(isIdle(&first));
  CHECK(isIdle(&second));
  CHECK_FALSE(first.isHeardThrough(&speaker));
  CHECK_FALSE(second.isHeardThrough(&speaker));
}

TEST_CASE("RoomFocus focused on the second Alto of a room of two gives the host's keys, keyset, mouse and pasted text to it only") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  focus.focus(1);
  typeInto(&focus);
  CHECK(isIdle(&first));
  CHECK_FALSE(isIdle(&second));
}

TEST_CASE("RoomFocus focused on the second Alto of a room of two connects the host's audio sink to it only, so only the focused Alto is heard") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  focus.focus(1);
  CHECK_FALSE(first.isHeardThrough(&speaker));
  CHECK(second.isHeardThrough(&speaker));
}

TEST_CASE("RoomFocus moved from the first Alto of a room of two to the second gives the host's input and audio sink to the second only: the first is no longer heard") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  focus.focus(0);
  focus.focus(1);
  typeInto(&focus);
  CHECK(isIdle(&first));
  CHECK_FALSE(isIdle(&second));
  CHECK_FALSE(first.isHeardThrough(&speaker));
  CHECK(second.isHeardThrough(&speaker));
}

TEST_CASE("RoomFocus back in the overview from the second Alto of a room of two gives the host's input to no Alto and silences the second") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  focus.focus(1);
  focus.overview();
  typeInto(&focus);
  CHECK(isIdle(&first));
  CHECK(isIdle(&second));
  CHECK_FALSE(first.isHeardThrough(&speaker));
  CHECK_FALSE(second.isHeardThrough(&speaker));
}

TEST_CASE("RoomFocus with no speaker of its own leaves each Alto of a room of two the one it has, as the focus moves, so both are heard") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        firstSpeaker;
  AudioSinkSpy        secondSpeaker;
  RoomFocus           focus({ &first, &second });
  first.connectAudioSink(&firstSpeaker);
  second.connectAudioSink(&secondSpeaker);
  focus.focus(0);
  focus.focus(1);
  typeInto(&focus);
  CHECK(isIdle(&first));
  CHECK_FALSE(isIdle(&second));
  CHECK(first.isHeardThrough(&firstSpeaker));
  CHECK(second.isHeardThrough(&secondSpeaker));
}

TEST_CASE("RoomFocus of one Alto starts with none focused, as with several: its host says which one is") {
  FocusableMachineSpy only;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &only }, &speaker);
  typeInto(&focus);
  CHECK(isIdle(&only));
  CHECK_FALSE(only.isHeardThrough(&speaker));
}

TEST_CASE("RoomFocus moved from the first Alto of a room of two to the second releases RED, held down on the first, so the first does not keep it down") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  focus.focus(0);
  focus.input()->pacer()->mouseButtonDown(MouseButton::RED);
  focus.focus(1);
  CHECK(keepsNothingDown(&first));
}

TEST_CASE("RoomFocus moved from the first Alto of a room of two to the second releases a key held down on the first, so the first does not keep it down") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  focus.focus(0);
  focus.input()->pacer()->keyDown(AltoKey::A);
  focus.focus(1);
  CHECK(keepsNothingDown(&first));
}

TEST_CASE("RoomFocus moved from the first Alto of a room of two to the second releases a keyset key held down on the first, so the first does not keep it down") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  focus.focus(0);
  focus.input()->pacer()->keysetKeyDown(KeysetKey::KEY_0);
  focus.focus(1);
  CHECK(keepsNothingDown(&first));
}

TEST_CASE("RoomFocus back in the overview releases what the host held down on the Alto it focused") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  focus.focus(1);
  typeInto(&focus);
  focus.overview();
  CHECK(keepsNothingDown(&second));
}

static bool isPointedAt(const FocusableMachineSpy& machine) {
  return machine.pointerSpy().hasMoved() || machine.pointerSpy().hasYielded();
}

static void pointWith(RoomFocus* focus) {
  focus->pointer()->moveTo(300, 200);
  focus->pointer()->yieldMouse();
}

TEST_CASE("RoomFocus focused on the second Alto of a room of two gives the host the second's pointer, as it gives its input: the first's is not moved") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  focus.focus(1);
  pointWith(&focus);
  CHECK_FALSE(isPointedAt(first));
  CHECK(isPointedAt(second));
}

TEST_CASE("RoomFocus in the overview gives the host a pointer that moves no Alto's mouse") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  focus.focus(1);
  focus.overview();
  pointWith(&focus);
  CHECK_FALSE(isPointedAt(first));
  CHECK_FALSE(isPointedAt(second));
}

TEST_CASE("RoomFocus focused on the only Alto of a room gives the host that Alto's pointer") {
  FocusableMachineSpy only;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &only }, &speaker);
  focus.focus(0);
  pointWith(&focus);
  CHECK(isPointedAt(only));
}

TEST_CASE("RoomFocus paused lets go of what was held down on the focused Alto, and gives it no key, keyset, mouse button, motion or pointer until it resumes") {
  FocusableMachineSpy machine;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &machine }, &speaker);
  focus.focus(0);
  focus.input()->pacer()->keyDown(AltoKey::A);
  focus.pause();
  CHECK(keepsNothingDown(&machine));
  focus.input()->pacer()->keyDown(AltoKey::A);
  focus.input()->pacer()->keysetKeyDown(KeysetKey::KEY_0);
  focus.input()->pacer()->mouseButtonDown(MouseButton::RED);
  focus.input()->mouseMoved(3, -2);
  CHECK(focus.pointer() != machine.pointer());
  CHECK(isIdle(&machine));
  focus.resume();
  CHECK(focus.pointer() == machine.pointer());
  CHECK(isIdle(&machine));
  focus.input()->pacer()->keyDown(AltoKey::A);
  CHECK_FALSE(isIdle(&machine));
}

TEST_CASE("RoomFocus paused keeps a text typed by a button for the focused Alto, which types it once it resumes") {
  FocusableMachineSpy machine;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &machine }, &speaker);
  focus.focus(0);
  focus.pause();
  focus.paste("Hi");
  CHECK_FALSE(machine.input()->isAtRest());
}

TEST_CASE("RoomFocus paused still moves its focus: once it resumes, the Alto focused during the pause takes the input") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  focus.focus(0);
  focus.pause();
  focus.focus(1);
  typeInto(&focus);
  CHECK(isIdle(&first));
  CHECK(focus.pointer() != second.pointer());
  focus.resume();
  CHECK(focus.pointer() == second.pointer());
  CHECK(second.isHeardThrough(&speaker));
}
