#include "doctest.h"

#include "acceptance/SettledScreen.hpp"


TEST_SUITE_BEGIN("acceptance");

static const unsigned int WHITE_SCREEN = 0xC8ECFF6Fu;
static const unsigned int PROMPT       = 0x6DBE04BBu;
static const unsigned int BLINK        = 0x27D403EBu;
static const int          WINDOW       = 4;
static const int          MAJORITY     = 3;

static void sample(SettledScreen& screen, unsigned int frame, int times) {
  for (int time = 0; time < times; time++) {
    screen.sample(frame);
  }
}

TEST_CASE("SettledScreen has not settled before it has sampled a whole window of screens") {
  SettledScreen screen(WINDOW, MAJORITY);
  sample(screen, WHITE_SCREEN, WINDOW - 1);
  CHECK_FALSE(screen.hasSettled());
}

TEST_CASE("SettledScreen has settled on the screen that most samples of its window show, so that a screen a program flashes for a moment does not count") {
  SettledScreen screen(WINDOW, MAJORITY);
  sample(screen, PROMPT, 2);
  sample(screen, BLINK, 1);
  sample(screen, PROMPT, 1);
  CHECK(screen.hasSettled());
  CHECK(screen.frame() == PROMPT);
}

TEST_CASE("SettledScreen forgets the screens sampled before its window") {
  SettledScreen screen(WINDOW, MAJORITY);
  sample(screen, WHITE_SCREEN, WINDOW);
  sample(screen, PROMPT, MAJORITY);
  CHECK(screen.hasSettled());
  CHECK(screen.frame() == PROMPT);
}

TEST_CASE("SettledScreen has not settled while no screen fills the majority of its window") {
  SettledScreen screen(WINDOW, MAJORITY);
  sample(screen, WHITE_SCREEN, 2);
  sample(screen, PROMPT, 2);
  CHECK_FALSE(screen.hasSettled());
}

TEST_SUITE_END();
