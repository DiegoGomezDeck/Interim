#include "InputDevices_Emscripten.hpp"
#include "TestReport.hpp"
#include "audio/NoAudioSink.hpp"
#include "fakes/PacedInputMachineFake.hpp"
#include "fakes/RoomOfOneFake.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "input/MouseHand.hpp"
#include "input/PacedInput.hpp"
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
static const int         FINGER            = 7;
static const int         BEYOND_A_TAP      = 100;
static const bool        OPTION            = true;
static const bool        NO_OPTION         = false;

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

static bool dispatchTouch(const std::string& type, int x, int y) {
  const val box        = canvas().call<val>("getBoundingClientRect");
  val       touchInit  = val::object();
  touchInit.set("identifier", FINGER);
  touchInit.set("target", canvas());
  touchInit.set("clientX", box["left"].as<double>() + x);
  touchInit.set("clientY", box["top"].as<double>() + y);
  val touches = val::array();
  touches.call<void>("push", val::global("Touch").new_(touchInit));
  val init = eventInit();
  init.set("changedTouches", touches);
  return canvas().call<bool>("dispatchEvent", val::global("TouchEvent").new_(type, init));
}

static void showCanvasAtHalfItsSize() {
  canvas()["style"].set("width", std::to_string(canvas()["width"].as<int>() / 2) + "px");
  canvas()["style"].set("height", std::to_string(canvas()["height"].as<int>() / 2) + "px");
}

static void showCanvasAtItsSize() {
  canvas()["style"].set("width", std::string());
  canvas()["style"].set("height", std::string());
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
  RoomOfOneFake           room(&paced);
  InputDevices_Emscripten input(CANVAS_ID, room.focus());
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
  RoomOfOneFake           room(&paced);
  InputDevices_Emscripten input(CANVAS_ID, room.focus());
  const InputDevices      idle;
  const bool              prevented = !dispatchKey("keydown", "F12");
  const std::string       words     = keyboardWords(devices);
  TestReport::check("InputDevices_Emscripten ignores a key the Alto lacks", words == keyboardWords(idle), words);
  TestReport::check("InputDevices_Emscripten leaves a key the Alto lacks to the browser", !prevented, prevented ? "prevented" : "not prevented");
}

static void checkKeysetKeys() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  RoomOfOneFake           room(&paced);
  InputDevices_Emscripten input(CANVAS_ID, room.focus());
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
  RoomOfOneFake           room(&paced);
  InputDevices_Emscripten input(CANVAS_ID, room.focus());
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
  RoomOfOneFake           room(&paced);
  InputDevices_Emscripten input(CANVAS_ID, room.focus());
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
  RoomOfOneFake           room(&paced);
  InputDevices_Emscripten input(CANVAS_ID, room.focus());
  InputDevices            expected;
  MouseHand               expectedHand(expected.mouse());
  expectedHand.move(MOVES, -MOVES);
  dispatchMouse(canvas(), "mousemove", MAIN, MOVES, -MOVES, NO_OPTION);
  const std::string codes = mouseCodes(paced.mouseHand(), devices);
  TestReport::check("InputDevices_Emscripten hands a mousemove's movement on the canvas to the MouseHand of its PacedInput, which turns the mouse as a MouseHand moved as far does", codes == mouseCodes(&expectedHand, expected), codes);
}

static void checkTap() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  RoomOfOneFake           room(&paced);
  InputDevices_Emscripten input(CANVAS_ID, room.focus());
  const InputDevices      idle;
  InputDevices            expected;
  expected.mouseButtonDown(MouseButton::RED);
  const bool           beganPrevented = !dispatchTouch("touchstart", 0, 0);
  const unsigned short touched        = devices.read(UTILIN);
  TestReport::check("InputDevices_Emscripten presses no mouse button while a finger rests on the canvas", touched == idle.read(UTILIN), std::to_string(touched));
  const bool           endedPrevented = !dispatchTouch("touchend", 0, 0);
  const unsigned short down           = devices.read(UTILIN);
  TestReport::check("InputDevices_Emscripten clicks RED for a tap on the canvas", down == expected.read(UTILIN), std::to_string(down));
  TestReport::check("InputDevices_Emscripten keeps the touches on the canvas from the browser, so it neither scrolls the page nor makes them mouse events", beganPrevented && endedPrevented, beganPrevented && endedPrevented ? "prevented" : "not prevented");
  paced.elapse(MOUSE_HOLD);
  const unsigned short up = devices.read(UTILIN);
  TestReport::check("InputDevices_Emscripten releases a tap's RED once it has been held six fields", up == idle.read(UTILIN), std::to_string(up));
}

static void checkDrag() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  RoomOfOneFake           room(&paced);
  InputDevices_Emscripten input(CANVAS_ID, room.focus());
  InputDevices            expected;
  MouseHand               expectedHand(expected.mouse());
  expectedHand.move(2 * MOVES, -2 * MOVES);
  showCanvasAtHalfItsSize();
  dispatchTouch("touchstart", 0, 0);
  dispatchTouch("touchmove", BEYOND_A_TAP, BEYOND_A_TAP);
  dispatchTouch("touchmove", BEYOND_A_TAP + MOVES, BEYOND_A_TAP - MOVES);
  dispatchTouch("touchend", BEYOND_A_TAP + MOVES, BEYOND_A_TAP - MOVES);
  showCanvasAtItsSize();
  const std::string codes = mouseCodes(paced.mouseHand(), devices);
  TestReport::check("InputDevices_Emscripten moves the mouse by as many points of the Alto's screen as a finger drags over on the canvas, however small the page shows it", codes == mouseCodes(&expectedHand, expected), codes);
}

static void checkCancelledTouch() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  RoomOfOneFake           room(&paced);
  InputDevices_Emscripten input(CANVAS_ID, room.focus());
  const InputDevices      idle;
  dispatchTouch("touchstart", 0, 0);
  dispatchTouch("touchcancel", 0, 0);
  dispatchTouch("touchend", 0, 0);
  const unsigned short buttons = devices.read(UTILIN);
  TestReport::check("InputDevices_Emscripten clicks nothing for a touch the browser cancels", buttons == idle.read(UTILIN), std::to_string(buttons));
}

static void checkButtonsOfThePage() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  RoomOfOneFake           room(&paced);
  InputDevices_Emscripten input(CANVAS_ID, room.focus());
  const InputDevices      idle;
  InputDevices            expected;
  expected.mouseButtonDown(MouseButton::BLUE);
  input.mouseButtonDown(SECONDARY);
  paced.elapse(MOUSE_HOLD);
  const unsigned short down = devices.read(UTILIN);
  TestReport::check("InputDevices_Emscripten holds the mouse button of a button of the page while it is held", down == expected.read(UTILIN), std::to_string(down));
  input.mouseButtonUp(SECONDARY);
  const unsigned short up = devices.read(UTILIN);
  TestReport::check("InputDevices_Emscripten releases it when the page's button is let go", up == idle.read(UTILIN), std::to_string(up));
}

static void checkClickBetweenTwoFrames() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  RoomOfOneFake           room(&paced);
  InputDevices_Emscripten input(CANVAS_ID, room.focus());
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
  RoomOfOneFake           room(&paced);
  InputDevices_Emscripten input(CANVAS_ID, room.focus());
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
  RoomOfOneFake           room(&paced);
  InputDevices_Emscripten input(CANVAS_ID, room.focus());
  const InputDevices      idle;
  const bool              prevented = !dispatchPasteShortcut();
  const std::string       words     = keyboardWords(devices);
  TestReport::check("InputDevices_Emscripten does not press V for the V of the paste shortcut, Ctrl+V or Cmd+V", words == keyboardWords(idle), words);
  TestReport::check("InputDevices_Emscripten leaves the paste shortcut's keydown to the browser, so it fires the paste event", !prevented, prevented ? "prevented" : "not prevented");
}

static void checkPastedText() {
  InputDevices            devices;
  PacedInput              paced(&devices);
  RoomOfOneFake           room(&paced);
  InputDevices_Emscripten input(CANVAS_ID, room.focus());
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
  PacedInputMachineFake   first(&firstPaced);
  InputDevices            secondDevices;
  PacedInput              secondPaced(&secondDevices);
  PacedInputMachineFake   second(&secondPaced);
  NoAudioSink             silence;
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
  RoomOfOneFake           room(&paced);
  InputDevices_Emscripten input(CANVAS_ID, room.focus());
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
  checkTap();
  checkDrag();
  checkCancelledTouch();
  checkButtonsOfThePage();
  checkClickBetweenTwoFrames();
  checkKeystrokeBetweenTwoFrames();
  checkPasteShortcut();
  checkPastedText();
  checkKeysOfTheFocusedAlto();
  checkContextMenu();
  TestReport::done();
  return 0;
}
