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

TEST_CASE("RoomText gives the help of the only Alto of a room of one, and the room's own help for a room of several") {
  const Room ofOne     = RoomJSON::read("alone.json", "{\"help\": \"Of the room\", \"machines\": [{\"label\": \"Alto I\", \"help\": \"Of the Alto\", \"drive0\": null}]}");
  const Room ofSeveral = RoomJSON::read("pair.json", "{\"help\": \"Of the room\", \"machines\": [{\"label\": \"Alto I\", \"help\": \"Of the Alto\", \"drive0\": null}, {\"label\": \"Alto II\", \"help\": \"Of the other\", \"drive0\": null}]}");
  CHECK(RoomText::help(ofOne) == "Of the Alto");
  CHECK(RoomText::help(ofSeveral) == "Of the room");
}
