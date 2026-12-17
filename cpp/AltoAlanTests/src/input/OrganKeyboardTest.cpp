#include "doctest.h"

#include "input/OrganKeyboard.hpp"


static const unsigned short IDLE_WORD = 0176000;

TEST_CASE("OrganKeyboard reads 176000B while no key is depressed: its top 6 bits are active low and the rest read 0, as in ContrAlto 2") {
  const OrganKeyboard organKeyboard;
  CHECK(organKeyboard.read() == IDLE_WORD);
}
