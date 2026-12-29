#include "doctest.h"

#include "panels/RoomButton.hpp"


TEST_CASE("RoomButton names the switch that shows it and says for two seconds how to bring it back once hidden") {
  CHECK(RoomButton::name() == "Room button");
  CHECK(RoomButton::detail() == "The round one, and the other buttons and signs over the room");
  CHECK(RoomButton::howToBringBack() == "To bring the room button back, hold still on the background for two seconds");
  CHECK(RoomButton::NOTICE_SECONDS == 2);
}

TEST_CASE("RoomButton is brought back by what holds still for two seconds, within 10 points") {
  CHECK(RoomButton::HOLD_SECONDS == 2);
  CHECK(RoomButton::isStill(PagePoint(100, 100), PagePoint(106, 107)));
  CHECK_FALSE(RoomButton::isStill(PagePoint(100, 100), PagePoint(108, 108)));
}
