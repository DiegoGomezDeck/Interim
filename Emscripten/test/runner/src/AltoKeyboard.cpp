#include "AltoKeyboard.hpp"


AltoKeyboard::AltoKeyboard(const Page& page) :
  _page(page)
{
}

void AltoKeyboard::type(const std::vector<std::string>& codes) const {
  for (const std::string& code : codes) {
    _page.keyDown(code);
    _page.waitForTimeout(KEY_HOLD_MILLIS);
    _page.keyUp(code);
  }
}

void AltoKeyboard::typeShifted(const std::string& code) const {
  _page.keyDown("Shift");
  _page.keyDown(code);
  _page.waitForTimeout(KEY_HOLD_MILLIS);
  _page.keyUp(code);
  _page.keyUp("Shift");
}
