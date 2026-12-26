#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "room/RoomText.hpp"

#include <string>
#include <vector>


TEST_CASE("RoomText says how many Altos a room has, and details it as the label of each, in the room's order, as the lobbies show them") {
  const Room room = RoomJSON::read("music-xmsmall.json", "{\"machines\": [{\"label\": \"Alto I: Music\", \"drive0\": null}, {\"label\": \"Alto II XM: Smalltalk-76\", \"drive0\": null}]}");
  CHECK(RoomText::altos(room) == "2 Altos");
  CHECK(RoomText::details(room) == std::vector<std::string>{"Alto I: Music", "Alto II XM: Smalltalk-76"});
}
