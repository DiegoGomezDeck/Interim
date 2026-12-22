#include "doctest.h"

#include "KeyCodes.hpp"

#include <string>
#include <vector>


TEST_CASE("KeyCodes gives the key codes that type a command on the Alto, ending in Enter") {
  CHECK(KeyCodes::typing("hh") == std::vector<std::string>({ "KeyH", "KeyH", "Enter" }));
}

TEST_CASE("KeyCodes types digits, spaces, periods, semicolons and slashes with their own keys") {
  CHECK(KeyCodes::typing("12/18 1.;") == std::vector<std::string>({ "Digit1", "Digit2", "Slash", "Digit1", "Digit8", "Space", "Digit1", "Period", "Semicolon", "Enter" }));
}

TEST_CASE("KeyCodes refuses a character whose key it does not know") {
  CHECK_THROWS_WITH(KeyCodes::typing("a-b"), "no key code for -");
  CHECK_THROWS_WITH(KeyCodes::typing("?"), "no key code for ?");
}
