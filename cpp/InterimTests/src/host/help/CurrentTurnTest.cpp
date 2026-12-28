#include "doctest.h"

#include "help/CurrentTurn.hpp"
#include "help/TurnOrder.hpp"


static const int       GATEWAY = 0;
static const int       ALAN    = 1;
static const int       PRINTER = 2;
static const TurnOrder MAIL({ GATEWAY, ALAN, GATEWAY });

TEST_CASE("CurrentTurn is the first one until it goes to another") {
  CurrentTurn turn(MAIL);
  CHECK(turn.number() == 0);
  turn.goTo(1);
  CHECK(turn.number() == 1);
}

TEST_CASE("CurrentTurn gives each Alto its turn from the current one on") {
  CurrentTurn turn(MAIL);
  CHECK(turn.of(GATEWAY) == 0);
  turn.goTo(1);
  CHECK(turn.of(GATEWAY) == 2);
  CHECK(turn.of(ALAN) == 1);
}

TEST_CASE("CurrentTurn gives no turn to an Alto that has none") {
  CHECK_FALSE(CurrentTurn(MAIL).of(PRINTER).has_value());
}
