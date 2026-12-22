#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "room/RoomText.hpp"


TEST_CASE("RoomText details a room as the number of its Altos and the label of each, in the room's order, the line the iOS app's list shows under its name") {
  const Room room = RoomJSON::read("music-xmsmall.json", "{\"machines\": [{\"label\": \"Alto I: Music\", \"drive0\": null}, {\"label\": \"Alto II XM: Smalltalk-76\", \"drive0\": null}]}");
  CHECK(RoomText::details(room) == "2 Altos · Alto I: Music · Alto II XM: Smalltalk-76");
}
