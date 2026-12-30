#include "LaurelUser.hpp"

#include "input/AltoKey.hpp"


static const int NEW_FORM_X    = 90;
static const int FIELD_X       = 125;
static const int BODY_X        = 95;
static const int DELIVER_X     = 515;
static const int NEW_MAIL_X    = 255;
static const int DISPLAY_X     = 88;
static const int HARDCOPY_X    = 510;
static const int UPPER_MENU_Y  = 73;
static const int MIDDLE_MENU_Y = 253;
static const int LOWER_MENU_Y  = 517;
static const int SUBJECT_Y     = 540;
static const int TO_Y          = 552;
static const int CC_Y          = 564;
static const int BODY_Y        = 588;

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

void LaurelUser::deliver(const std::string& subject, const std::string& to, const std::string& letter) {
  invoke(NEW_FORM_X, LOWER_MENU_Y);
  _roomRun->runFor(FORM_CYCLES);
  replace(FIELD_X, SUBJECT_Y, subject);
  replace(FIELD_X, TO_Y, to);
  remove(FIELD_X, CC_Y);
  replace(BODY_X, BODY_Y, letter);
  invoke(DELIVER_X, LOWER_MENU_Y);
  _roomRun->runFor(MAIL_CYCLES);
}

void LaurelUser::readNewMail() {
  invoke(NEW_MAIL_X, UPPER_MENU_Y);
  _roomRun->runFor(MAIL_CYCLES);
  invoke(DISPLAY_X, MIDDLE_MENU_Y);
  _roomRun->runFor(MAIL_CYCLES);
}

void LaurelUser::hardcopy() {
  invoke(HARDCOPY_X, MIDDLE_MENU_Y);
  _roomRun->runFor(MAIL_CYCLES);
  invoke(HARDCOPY_X, MIDDLE_MENU_Y);
  _roomRun->runFor(PRINT_CYCLES);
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
