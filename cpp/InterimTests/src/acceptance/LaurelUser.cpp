#include "LaurelUser.hpp"

#include "input/AltoKey.hpp"


LaurelUser::LaurelUser(CabledRoomRun* roomRun, CabledStation* alto) :
  _roomRun(roomRun),
  _alto(alto)
{
}

void LaurelUser::invoke(int x, int y) {
  click(MouseButton::RED, x, y);
}

void LaurelUser::replace(int x, int y, const std::string& text) {
  click(MouseButton::YELLOW, x, y);
  _alto->type("r");
  _roomRun->runFor(LETTER_CYCLES);
  _alto->type(text.substr(0, 1));
  _roomRun->runFor(LETTER_CYCLES);
  _alto->type(text.substr(1));
  _roomRun->runFor(TYPING_CYCLES);
  typeESC();
}

void LaurelUser::remove(int x, int y) {
  click(MouseButton::YELLOW, x, y);
  _alto->type("d");
  _roomRun->runFor(TYPING_CYCLES);
}

void LaurelUser::click(MouseButton button, int x, int y) {
  _alto->moveMouseTo({ x, y });
  _roomRun->runFor(CLICK_CYCLES);
  _alto->press(button);
  _roomRun->runFor(CLICK_CYCLES);
  _alto->release(button);
  _roomRun->runFor(CLICK_CYCLES);
}

void LaurelUser::typeESC() {
  _alto->session()->input()->pacer()->keyDown(AltoKey::ESC);
  _roomRun->runFor(CLICK_CYCLES);
  _alto->session()->input()->pacer()->keyUp(AltoKey::ESC);
  _roomRun->runFor(CLICK_CYCLES);
}
