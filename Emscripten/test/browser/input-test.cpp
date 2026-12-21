#include "InputDevices_Emscripten.hpp"
#include "TestReport.hpp"
#include "audio/AudioSink.hpp"
#include "audio/NoAudioSink.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "input/MouseHand.hpp"
#include "input/PacedInput.hpp"
#include "room/FocusableMachine.hpp"
#include "room/RoomFocus.hpp"

#include <emscripten/val.h>

#include <string>

using emscripten::val;


static const char* const CANVAS_ID         = "altoScreen";
static const int         KBDAD             = 0177034;
static const int         KBDAD_END         = 0177037;
static const int         UTILIN            = 0177030;
static const int         MOVES             = 3;
static const int         MRT_WAKEUP_CYCLES = 224;
static const int         HALF_FIELD_READS  = 219;
static const int         MAIN              = 0;
static const int         SECONDARY         = 2;
static const int         HOLD              = (int) InputPacer::HOLD_CYCLES;
static const int         MOUSE_HOLD        = (int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES;
static const int         KEYSET_HOLD       = (int) InputPacer::KEYSET_KEY_HOLD_CYCLES;
static const bool        OPTION            = true;
static const bool        NO_OPTION         = false;

class PacedMachine : public FocusableMachine {
private:
  PacedInput* const _input;

public:
  explicit PacedMachine(PacedInput* input) :
  _input(input)
  {
  }

  PacedInput* input() override {
    return _input;
  }

  void connectAudioSink(AudioSink*) override {
  }

};

static NoAudioSink silence;

static val canvas() {
  return val::global("document").call<val>("getElementById", std::string(CANVAS_ID));
}

static void createCanvas() {
  val document = val::global("document");
  val created  = document.call<val>("createElement", std::string("canvas"));
  created.set("id", std::string(CANVAS_ID));
  document["body"].call<void>("appendChild", created);
}

static val eventInit() {
  val init = val::object();
  init.set("bubbles", true);
  init.set("cancelable", true);
  return init;
}

static bool dispatchKey(const std::string& type, const std::string& code) {
  val init = eventInit();
  init.set("code", code);
  return canvas().call<bool>("dispatchEvent", val::global("KeyboardEvent").new_(type, init));
}

static bool dispatchPasteShortcut() {
  val init = eventInit();
  init.set("code", std::string("KeyV"));
  init.set("key", std::string("v"));
  init.set("ctrlKey", true);
  init.set("metaKey", true);
  return canvas().call<bool>("dispatchEvent", val::global("KeyboardEvent").new_(std::string("keydown"), init));
}

static bool dispatchPaste(const std::string& text) {
  val clipboard = val::global("DataTransfer").new_();
  clipboard.call<void>("setData", std::string("text/plain"), text);
  val init = eventInit();
  init.set("clipboardData", clipboard);
  return canvas().call<bool>("dispatchEvent", val::global("ClipboardEvent").new_(std::string("paste"), init));
}

static bool dispatchMouse(val target, const std::string& type, int button, int movementX, int movementY, bool altKey) {
  val init = eventInit();
  init.set("button", button);
  init.set("altKey", altKey);
  init.set("movementX", movementX);
  init.set("movementY", movementY);
  return target.call<bool>("dispatchEvent", val::global("MouseEvent").new_(type, init));
}

static std::string keyboardWords(const InputDevices& devices) {
  std::string words;
  for (int address = KBDAD; address <= KBDAD_END; address++) {
    words += std::to_string(devices.read(address)) + " ";
  }
  return words;
}

static std::string mouseCodes(MouseHand* hand, InputDevices& devices) {
  std::string codes;
  for (int read = 0; read < HALF_FIELD_READS; read++) {
    hand->elapse(MRT_WAKEUP_CYCLES);
    codes += std::to_string(devices.mouse()->readMouse()) + " ";
  }
  return codes;
}

static void checkKeys() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  PacedMachine            machine(&paced);
  RoomFocus               focus({ &machine }, &silence);
  InputDevices_Emscripten input(CANVAS_ID, &focus);
  InputDevices            expected;
  expected.keyDown(AltoKey::A);
  const bool        prevented = !dispatchKey("keydown", "KeyA");
  const std::string down      = keyboardWords(devices);
  TestReport::check("InputDevices_Emscripten presses the AltoKey of a keydown's code", down == keyboardWords(expected), down);
  TestReport::check("InputDevices_Emscripten keeps an AltoKey's keydown from the browser", prevented, prevented ? "prevented" : "not prevented");
  dispatchKey("keyup", "KeyA");
  paced.elapse(HOLD);
  expected.keyUp(AltoKey::A);
  const std::string up = keyboardWords(devices);
  TestReport::check("InputDevices_Emscripten releases the AltoKey of a keyup's code once the press has been held two fields", up == keyboardWords(expected), up);
}

static void checkKeysTheAltoLacks() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  PacedMachine            machine(&paced);
  RoomFocus               focus({ &machine }, &silence);
  InputDevices_Emscripten input(CANVAS_ID, &focus);
  const InputDevices      idle;
  const bool              prevented = !dispatchKey("keydown", "F12");
  const std::string       words     = keyboardWords(devices);
  TestReport::check("InputDevices_Emscripten ignores a key the Alto lacks", words == keyboardWords(idle), words);
  TestReport::check("InputDevices_Emscripten leaves a key the Alto lacks to the browser", !prevented, prevented ? "prevented" : "not prevented");
}

static void checkKeysetKeys() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  PacedMachine            machine(&paced);
  RoomFocus               focus({ &machine }, &silence);
  InputDevices_Emscripten input(CANVAS_ID, &focus);
  InputDevices            expected;
  expected.keysetKeyDown(KeysetKey::KEY_0);
  dispatchKey("keydown", "F5");
  const unsigned short down = devices.read(UTILIN);
  TestReport::check("InputDevices_Emscripten presses the keyset key of a keydown's code", down == expected.read(UTILIN), std::to_string(down));
  dispatchKey("keyup", "F5");
  paced.elapse(KEYSET_HOLD);
  expected.keysetKeyUp(KeysetKey::KEY_0);
  const unsigned short up = devices.read(UTILIN);
  TestReport::check("InputDevices_Emscripten releases the keyset key of a keyup's code once the press has been held six fields", up == expected.read(UTILIN), std::to_string(up));
}

static void checkMouseButtons() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  PacedMachine            machine(&paced);
  RoomFocus               focus({ &machine }, &silence);
  InputDevices_Emscripten input(CANVAS_ID, &focus);
  InputDevices            expected;
  expected.mouseButtonDown(MouseButton::BLUE);
  dispatchMouse(canvas(), "mousedown", SECONDARY, 0, 0, NO_OPTION);
  const unsigned short down = devices.read(UTILIN);
  TestReport::check("InputDevices_Emscripten presses the mouse button of a mousedown on the canvas", down == expected.read(UTILIN), std::to_string(down));
  dispatchMouse(val::global("window"), "mouseup", SECONDARY, 0, 0, NO_OPTION);
  paced.elapse(MOUSE_HOLD);
  expected.mouseButtonUp(MouseButton::BLUE);
  const unsigned short up = devices.read(UTILIN);
  TestReport::check("InputDevices_Emscripten releases the mouse button of a mouseup anywhere in the window once the press has been held six fields", up == expected.read(UTILIN), std::to_string(up));
}

static void checkOptionClick() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  PacedMachine            machine(&paced);
  RoomFocus               focus({ &machine }, &silence);
  InputDevices_Emscripten input(CANVAS_ID, &focus);
  InputDevices            expected;
  expected.mouseButtonDown(MouseButton::YELLOW);
  dispatchMouse(canvas(), "mousedown", MAIN, 0, 0, OPTION);
  const unsigned short down = devices.read(UTILIN);
  TestReport::check("InputDevices_Emscripten presses YELLOW for an Option+click (Alt+click) of the left button on the canvas", down == expected.read(UTILIN), std::to_string(down));
  dispatchMouse(val::global("window"), "mouseup", MAIN, 0, 0, NO_OPTION);
  paced.elapse(MOUSE_HOLD);
  expected.mouseButtonUp(MouseButton::YELLOW);
  const unsigned short up = devices.read(UTILIN);
  TestReport::check("InputDevices_Emscripten releases YELLOW at the mouseup of an Option+click even when Option was let go first", up == expected.read(UTILIN), std::to_string(up));
}

static void checkMouseMotion() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  PacedMachine            machine(&paced);
  RoomFocus               focus({ &machine }, &silence);
  InputDevices_Emscripten input(CANVAS_ID, &focus);
  InputDevices            expected;
  MouseHand               expectedHand(expected.mouse());
  expectedHand.move(MOVES, -MOVES);
  dispatchMouse(canvas(), "mousemove", MAIN, MOVES, -MOVES, NO_OPTION);
  const std::string codes = mouseCodes(paced.mouseHand(), devices);
  TestReport::check("InputDevices_Emscripten hands a mousemove's movement on the canvas to the MouseHand of its PacedInput, which turns the mouse as a MouseHand moved as far does", codes == mouseCodes(&expectedHand, expected), codes);
}

static void checkClickBetweenTwoFrames() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  PacedMachine            machine(&paced);
  RoomFocus               focus({ &machine }, &silence);
  InputDevices_Emscripten input(CANVAS_ID, &focus);
  InputDevices            expected;
  expected.mouseButtonDown(MouseButton::RED);
  dispatchMouse(canvas(), "mousedown", MAIN, 0, 0, NO_OPTION);
  dispatchMouse(val::global("window"), "mouseup", MAIN, 0, 0, NO_OPTION);
  const unsigned short down = devices.read(UTILIN);
  TestReport::check("InputDevices_Emscripten keeps a mouse button pressed for the Alto's next poll when its mousedown and mouseup come between two frames", down == expected.read(UTILIN), std::to_string(down));
  paced.elapse(MOUSE_HOLD - 1);
  const unsigned short held = devices.read(UTILIN);
  TestReport::check("InputDevices_Emscripten keeps that mouse button pressed until it has been held six fields", held == expected.read(UTILIN), std::to_string(held));
  paced.elapse(1);
  expected.mouseButtonUp(MouseButton::RED);
  const unsigned short up = devices.read(UTILIN);
  TestReport::check("InputDevices_Emscripten releases that mouse button once it has been held six fields", up == expected.read(UTILIN), std::to_string(up));
}

static void checkKeystrokeBetweenTwoFrames() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  PacedMachine            machine(&paced);
  RoomFocus               focus({ &machine }, &silence);
  InputDevices_Emscripten input(CANVAS_ID, &focus);
  InputDevices            expected;
  expected.keyDown(AltoKey::A);
  dispatchKey("keydown", "KeyA");
  dispatchKey("keyup", "KeyA");
  const std::string down = keyboardWords(devices);
  TestReport::check("InputDevices_Emscripten keeps a key pressed for the Alto's next poll when its keydown and keyup come between two frames", down == keyboardWords(expected), down);
  paced.elapse(HOLD);
  expected.keyUp(AltoKey::A);
  const std::string up = keyboardWords(devices);
  TestReport::check("InputDevices_Emscripten releases that key once it has been held two fields", up == keyboardWords(expected), up);
}

static void checkPasteShortcut() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  PacedMachine            machine(&paced);
  RoomFocus               focus({ &machine }, &silence);
  InputDevices_Emscripten input(CANVAS_ID, &focus);
  const InputDevices      idle;
  const bool              prevented = !dispatchPasteShortcut();
  const std::string       words     = keyboardWords(devices);
  TestReport::check("InputDevices_Emscripten does not press V for the V of the paste shortcut, Ctrl+V or Cmd+V", words == keyboardWords(idle), words);
  TestReport::check("InputDevices_Emscripten leaves the paste shortcut's keydown to the browser, so it fires the paste event", !prevented, prevented ? "prevented" : "not prevented");
}

static void checkPastedText() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  PacedMachine            machine(&paced);
  RoomFocus               focus({ &machine }, &silence);
  InputDevices_Emscripten input(CANVAS_ID, &focus);
  InputDevices            expected;
  const bool              prevented = !dispatchPaste("Hi");
  TestReport::check("InputDevices_Emscripten takes a paste event on the canvas from the browser", prevented, prevented ? "prevented" : "not prevented");
  expected.keyDown(AltoKey::SHIFT_RIGHT);
  paced.elapse(HOLD);
  const std::string shift = keyboardWords(devices);
  TestReport::check("InputDevices_Emscripten types the pasted text from the next frame: SHIFT_RIGHT down for the H of Hi", shift == keyboardWords(expected), shift);
  expected.keyDown(AltoKey::H);
  paced.elapse(HOLD);
  const std::string h = keyboardWords(devices);
  TestReport::check("InputDevices_Emscripten types the pasted text one change each two fields: then H down", h == keyboardWords(expected), h);
}

static void checkKeysOfTheFocusedAlto() {
  InputDevices            firstDevices;
  PacedInput              firstPaced(&firstDevices);
  PacedMachine            first(&firstPaced);
  InputDevices            secondDevices;
  PacedInput              secondPaced(&secondDevices);
  PacedMachine            second(&secondPaced);
  RoomFocus               focus({ &first, &second }, &silence);
  InputDevices_Emscripten input(CANVAS_ID, &focus);
  InputDevices            idle;
  InputDevices            expected;
  focus.focus(1);
  dispatchKey("keydown", "KeyA");
  expected.keyDown(AltoKey::A);
  const std::string focused = keyboardWords(secondDevices) + "| " + keyboardWords(firstDevices);
  TestReport::check("InputDevices_Emscripten presses a keydown's AltoKey on the Alto its room focuses when the key comes, not on the one it focused when the input was made",
                    focused == keyboardWords(expected) + "| " + keyboardWords(idle), focused);
}

static void checkContextMenu() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  PacedMachine            machine(&paced);
  RoomFocus               focus({ &machine }, &silence);
  InputDevices_Emscripten input(CANVAS_ID, &focus);
  const bool              prevented = !dispatchMouse(canvas(), "contextmenu", SECONDARY, 0, 0, NO_OPTION);
  TestReport::check("InputDevices_Emscripten keeps the context menu off the canvas, so the right button is BLUE", prevented, prevented ? "prevented" : "shown");
}

int main() {
  createCanvas();
  checkKeys();
  checkKeysTheAltoLacks();
  checkKeysetKeys();
  checkMouseButtons();
  checkOptionClick();
  checkMouseMotion();
  checkClickBetweenTwoFrames();
  checkKeystrokeBetweenTwoFrames();
  checkPasteShortcut();
  checkPastedText();
  checkKeysOfTheFocusedAlto();
  checkContextMenu();
  TestReport::done();
  return 0;
}
