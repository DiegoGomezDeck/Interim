#include "IcarusUser.hpp"

#include "demos/WebRooms.hpp"
#include "input/AltoKey.hpp"


static const ScreenPoint GET_DRAWING  = { 53, 57 };
static const ScreenPoint SYMBOLS      = { 38, 162 };
static const ScreenPoint VISIBLE      = { 37, 163 };
static const ScreenPoint OUTLINES_OFF = { 50, 142 };

IcarusUser::IcarusUser(CabledRoomRun* roomRun, CabledStation* alto) :
  _roomRun(roomRun),
  _alto(alto)
{
}

void IcarusUser::click(MouseButton button, const ScreenPoint& point) {
  _alto->moveMouseTo(point);
  _roomRun->runFor(CLICK_CYCLES);
  _alto->press(button);
  _roomRun->runFor(CLICK_CYCLES);
  _alto->release(button);
  _roomRun->runFor(CLICK_CYCLES);
}

void IcarusUser::strikeESC() {
  InputPacer* const keyboard = _alto->session()->input()->pacer();
  keyboard->keyDown(AltoKey::ESC);
  _roomRun->runFor(CLICK_CYCLES);
  keyboard->keyUp(AltoKey::ESC);
  _roomRun->runFor(MENU_CYCLES);
}

void IcarusUser::choose(const ScreenPoint& command) {
  click(MouseButton::RED, command);
  strikeESC();
}

void IcarusUser::openTheChip(const Room& room) {
  _roomRun->runFor(BOOT_CYCLES);
  _alto->type(WebRooms::typedBy(room.machine(0), "Icarus"));
  _roomRun->runFor(MENU_CYCLES);
  _alto->type("\r");
  _roomRun->runFor(START_CYCLES);
  choose(GET_DRAWING);
  _alto->type(WebRooms::typedBy(room.machine(0), "The chip"));
  _roomRun->runFor(READ_CYCLES);
}

void IcarusUser::change(const ScreenPoint& number, const std::string& value) {
  click(MouseButton::RED, number);
  _alto->type(value);
  _roomRun->runFor(CLICK_CYCLES);
  strikeESC();
}

void IcarusUser::lookAt(const ScreenPoint& point) {
  InputPacer* const keyboard = _alto->session()->input()->pacer();
  keyboard->keyDown(AltoKey::SPACE);
  _roomRun->runFor(CLICK_CYCLES);
  click(MouseButton::BLUE, point);
  keyboard->keyUp(AltoKey::SPACE);
  waitForTheDrawing();
}

void IcarusUser::showItsParts() {
  choose(SYMBOLS);
  choose(VISIBLE);
  strikeESC();
  choose(OUTLINES_OFF);
  waitForTheDrawing();
}

void IcarusUser::waitForTheDrawing() {
  _roomRun->runFor(DRAWING_CYCLES);
}
