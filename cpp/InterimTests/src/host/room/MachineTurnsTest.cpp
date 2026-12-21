#include "doctest.h"

#include "fakes/SteppedMachineSpy.hpp"
#include "room/MachineTurns.hpp"

#include <string>
#include <vector>


static const int NEVER = 1000;

TEST_CASE("MachineTurns steps each machine of its lane once a turn, in the lane's order, as one thread runs a room's Altos today") {
  std::vector<std::string> steps;
  SteppedMachineSpy        first("first", &steps, NEVER);
  SteppedMachineSpy        second("second", &steps, NEVER);
  MachineTurns             turns({ &first, &second });
  turns.step();
  turns.step();
  CHECK(steps == std::vector<std::string>{ "first", "second", "first", "second" });
}

TEST_CASE("MachineTurns steps no machine that has halted, and the others on") {
  std::vector<std::string> steps;
  SteppedMachineSpy        first("first", &steps, 1);
  SteppedMachineSpy        second("second", &steps, NEVER);
  MachineTurns             turns({ &first, &second });
  turns.step();
  turns.step();
  CHECK(steps == std::vector<std::string>{ "first", "second", "second" });
}

TEST_CASE("MachineTurns is over once every machine of its lane has halted, so its host stops calling it") {
  std::vector<std::string> steps;
  SteppedMachineSpy        first("first", &steps, 1);
  SteppedMachineSpy        second("second", &steps, 2);
  MachineTurns             turns({ &first, &second });
  CHECK_FALSE(turns.isOver());
  turns.step();
  CHECK_FALSE(turns.isOver());
  turns.step();
  CHECK(turns.isOver());
}
