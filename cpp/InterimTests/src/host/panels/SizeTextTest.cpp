#include "doctest.h"

#include "panels/SizeText.hpp"


TEST_CASE("SizeText says what the arrows of an Alto do now, one step at a time") {
  CHECK(SizeText::largerWhen(false) == "Make this Alto larger");
  CHECK(SizeText::largerWhen(true) == "Show only this Alto");
  CHECK(SizeText::smallerWhen(false) == "Show every Alto as large as the others");
  CHECK(SizeText::smallerWhen(true) == "Show the room again");
}

TEST_CASE("SizeText says it in one word on the tiles of a card") {
  CHECK(SizeText::larger() == "Larger");
  CHECK(SizeText::smaller() == "Smaller");
}
