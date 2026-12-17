#include "doctest.h"

#include "input/OrganKeyboard.hpp"


static const int            ORGAN_KEYBOARD_ADDRESS = 0177140;
static const unsigned short IDLE_WORD              = 0176000;

TEST_CASE("OrganKeyboard reads 176000B while no key is depressed: its top 6 bits are active low and the rest read 0, as in ContrAlto 2") {
  const OrganKeyboard organKeyboard;
  CHECK(organKeyboard.read() == IDLE_WORD);
}

TEST_CASE("OrganKeyboard answers to its sixteen addresses, 177140B to 177157B (manual appendix H, as ContrAlto 2)") {
  CHECK_FALSE(OrganKeyboard::isOrganKeyboard(ORGAN_KEYBOARD_ADDRESS - 1));
  CHECK(OrganKeyboard::isOrganKeyboard(ORGAN_KEYBOARD_ADDRESS));
  CHECK(OrganKeyboard::isOrganKeyboard(ORGAN_KEYBOARD_ADDRESS + 15));
  CHECK_FALSE(OrganKeyboard::isOrganKeyboard(ORGAN_KEYBOARD_ADDRESS + 16));
}
