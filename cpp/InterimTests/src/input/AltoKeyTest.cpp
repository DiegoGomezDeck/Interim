#include "doctest.h"

#include "input/AltoKey.hpp"
#include "input/Keyboard.hpp"


TEST_CASE("AltoKey numbers the 61 keys of the Microswitch keyboard from 0, in the word and bit order of manual figure 6") {
  CHECK((int) AltoKey::DIGIT_5      == 0);
  CHECK((int) AltoKey::BS           == 15);
  CHECK((int) AltoKey::DIGIT_3      == 16);
  CHECK((int) AltoKey::DIGIT_1      == 32);
  CHECK((int) AltoKey::R            == 47);
  CHECK((int) AltoKey::BLANK_BOTTOM == Keyboard::KEY_COUNT - 1);
}
