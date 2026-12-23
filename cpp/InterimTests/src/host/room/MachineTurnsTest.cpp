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

TEST_CASE("MachineTurns whose machines have all halted steps one again once it runs, as an Alto turned on") {
  std::vector<std::string> steps;
  SteppedMachineSpy        first("first", &steps, 1);
  SteppedMachineSpy        second("second", &steps, 1);
  MachineTurns             turns({ &first, &second });
  turns.step();
  turns.step();
  second.runAgain();
  turns.step();
  CHECK(steps == std::vector<std::string>{ "first", "second", "second" });
}
