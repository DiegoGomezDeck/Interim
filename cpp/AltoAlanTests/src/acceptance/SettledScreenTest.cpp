#include "doctest.h"

#include "acceptance/SettledScreen.hpp"


static const unsigned int WHITE_SCREEN = 0xC8ECFF6Fu;
static const unsigned int PROMPT       = 0x6DBE04BBu;

TEST_CASE("SettledScreen has not settled before it samples a screen") {
  const SettledScreen screen;
  CHECK(screen.settledCycles(1000) == 0);
}

TEST_CASE("SettledScreen tells how many cycles the screen it sampled has stayed the same since it first sampled it") {
  SettledScreen screen;
  screen.sample(100, WHITE_SCREEN);
  screen.sample(200, WHITE_SCREEN);
  screen.sample(300, WHITE_SCREEN);
  CHECK(screen.frame() == WHITE_SCREEN);
  CHECK(screen.settledCycles(350) == 250);
}

TEST_CASE("SettledScreen starts settling again when the screen changes") {
  SettledScreen screen;
  screen.sample(100, WHITE_SCREEN);
  screen.sample(200, PROMPT);
  screen.sample(300, PROMPT);
  CHECK(screen.frame() == PROMPT);
  CHECK(screen.settledCycles(300) == 100);
}
