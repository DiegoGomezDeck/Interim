#include "UGHUser.hpp"

#include "acceptance/ScreenArea.hpp"
#include "input/AltoKey.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"


static const ScreenArea OUTLINE = { 0, 58, 606, 400 };

UGHUser::UGHUser(CabledRoomRun* roomRun, CabledStation* alto) :
  _roomRun(roomRun),
  _alto(alto)
{
}

void UGHUser::type(const std::string& text) {
  _alto->type(text);
  _roomRun->runFor(KEY_CYCLES * (long long) text.size());
}

void UGHUser::chord(char letter) {
  InputPacer* const keyset = _alto->session()->input()->pacer();
  const int         number = letter - 'a' + 1;
  for (int key = 0; key < KEYSET_KEYS; key++) {
    if ((number >> (KEYSET_KEYS - 1 - key) & 1) != 0) {
      keyset->keysetKeyDown((KeysetKey) key);
    }
  }
  _roomRun->runFor(KEY_CYCLES);
  for (int key = 0; key < KEYSET_KEYS; key++) {
    if ((number >> (KEYSET_KEYS - 1 - key) & 1) != 0) {
      keyset->keysetKeyUp((KeysetKey) key);
    }
  }
  _roomRun->runFor(KEY_CYCLES);
}

void UGHUser::chords(const std::string& letters) {
  for (const char letter : letters) {
    chord(letter);
  }
}

void UGHUser::click(const ScreenPoint& point) {
  _alto->moveMouseTo(point);
  _roomRun->runFor(CLICK_CYCLES);
  _alto->press(MouseButton::RED);
  _roomRun->runFor(CLICK_CYCLES);
  _alto->release(MouseButton::RED);
  _roomRun->runFor(CLICK_CYCLES);
}

void UGHUser::accept() {
  InputPacer* const keyboard = _alto->session()->input()->pacer();
  keyboard->keyDown(AltoKey::ESC);
  _roomRun->runFor(KEY_CYCLES);
  keyboard->keyUp(AltoKey::ESC);
  _roomRun->runFor(COMMAND_CYCLES);
}

void UGHUser::acceptWithTheMouse() {
  click(EMPTY_SPACE);
  _roomRun->runFor(COMMAND_CYCLES);
}

void UGHUser::load(const std::string& file) {
  type("lm" + file);
  accept();
  accept();
  waitForTheFile();
}

void UGHUser::waitForTheFile() {
  _roomRun->runFor(FILE_CYCLES);
}

std::string UGHUser::outline() {
  _alto->moveMouseTo(EMPTY_SPACE);
  _roomRun->runFor(CLICK_CYCLES);
  return _alto->ink(OUTLINE);
}
