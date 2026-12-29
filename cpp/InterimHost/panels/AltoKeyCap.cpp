#include "AltoKeyCap.hpp"


static const AltoKey SPECIAL_KEYS[] = {
  AltoKey::ESC, AltoKey::LF, AltoKey::DEL, AltoKey::TAB, AltoKey::BS, AltoKey::CTRL, AltoKey::RETURN, AltoKey::LOCK,
  AltoKey::SHIFT_LEFT, AltoKey::SHIFT_RIGHT, AltoKey::BLANK_TOP, AltoKey::BLANK_MIDDLE, AltoKey::BLANK_BOTTOM
};

AltoKeyCap::AltoKeyCap(AltoKey itsKey, const std::string& itsLabel, int itsRow, double itsColumn, double itsWidth) :
  key(itsKey),
  label(itsLabel),
  row(itsRow),
  column(itsColumn),
  width(itsWidth)
{
}

bool AltoKeyCap::isSpecial() const {
  for (const AltoKey special : SPECIAL_KEYS) {
    if (special == key) {
      return true;
    }
  }
  return false;
}
