#include "PoppyUser.hpp"

#include "acceptance/ScreenArea.hpp"
#include "input/MouseButton.hpp"

#include <algorithm>


static const ScreenArea PAGE       = { 0, 121, 606, 687 };
static const ScreenArea FONTS_TERM = { 30, 484, 40, 13 };

PoppyUser::PoppyUser(CabledRoomRun* roomRun, CabledStation* alto) :
  _roomRun(roomRun),
  _alto(alto)
{
}

void PoppyUser::click(const ScreenPoint& point, long long cycles) {
  _alto->moveMouseTo(point);
  _roomRun->runFor(CLICK_CYCLES);
  _alto->press(MouseButton::RED);
  _roomRun->runFor(CLICK_CYCLES);
  _alto->release(MouseButton::RED);
  _roomRun->runFor(CLICK_CYCLES);
  _alto->moveMouseTo(BACK);
  _roomRun->runFor(cycles);
}

void PoppyUser::answer(const std::string& text, long long cycles) {
  _alto->type(text.substr(0, 1));
  _roomRun->runFor(FIRST_LETTER_CYCLES);
  _alto->type(text.substr(1) + "\r");
  _roomRun->runFor(cycles);
}

std::string PoppyUser::page() {
  return _alto->ink(PAGE);
}

std::string PoppyUser::pageAt(const ScreenPoint& link, long long cycles) {
  click(link, cycles);
  return page();
}

long long PoppyUser::blackDotsOfFonts() {
  const std::string ink = _alto->ink(FONTS_TERM);
  return std::count(ink.begin(), ink.end(), '#');
}
