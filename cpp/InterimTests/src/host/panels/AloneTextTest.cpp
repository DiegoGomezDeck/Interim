#include "doctest.h"

#include "panels/AloneText.hpp"


TEST_CASE("AloneText offers to show only one Alto, and the room again once it is alone") {
  CHECK(AloneText::offeredWhen(false) == "Show only this Alto");
  CHECK(AloneText::offeredWhen(true) == "Show the room again");
}

TEST_CASE("AloneText says it in one word on the tile of a card") {
  CHECK(AloneText::tileWhen(false) == "Alone");
  CHECK(AloneText::tileWhen(true) == "Room");
}
