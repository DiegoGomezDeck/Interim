#include "AltoKeyCap.hpp"

#include <algorithm>
#include <iterator>


static const AltoKey SPECIAL_KEYS[] = {
  AltoKey::ESC, AltoKey::LF, AltoKey::DEL, AltoKey::TAB, AltoKey::BS, AltoKey::CTRL, AltoKey::RETURN, AltoKey::LOCK,
  AltoKey::SHIFT_LEFT, AltoKey::SHIFT_RIGHT, AltoKey::BLANK_TOP, AltoKey::BLANK_MIDDLE, AltoKey::BLANK_BOTTOM
};

bool AltoKeyCap::isSpecial() const {
  return std::find(std::begin(SPECIAL_KEYS), std::end(SPECIAL_KEYS), key) != std::end(SPECIAL_KEYS);
}
