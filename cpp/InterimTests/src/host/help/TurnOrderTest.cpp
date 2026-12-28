#include "doctest.h"

#include "help/TurnOrder.hpp"


static const int       GATEWAY = 0;
static const int       ALAN    = 1;
static const int       PRINTER = 2;
static const TurnOrder MAIL({ GATEWAY, ALAN, GATEWAY, ALAN });

TEST_CASE("TurnOrder gives an Alto the current turn when it is its own, or else its next one") {
  CHECK(MAIL.turnOf(GATEWAY, 0) == 0);
  CHECK(MAIL.turnOf(ALAN, 0) == 1);
  CHECK(MAIL.turnOf(GATEWAY, 1) == 2);
}

TEST_CASE("TurnOrder gives an Alto that did all its turns the last of them") {
  CHECK(MAIL.turnOf(GATEWAY, 3) == 2);
}

TEST_CASE("TurnOrder gives no turn to an Alto that has none") {
  CHECK_FALSE(MAIL.turnOf(PRINTER, 0).has_value());
  CHECK_FALSE(TurnOrder({}).turnOf(GATEWAY, 0).has_value());
}
