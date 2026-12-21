#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RunCatalogue.hpp"
#include "fakes/RunFolderFake.hpp"
#include "room/RoomText.hpp"


TEST_CASE("RoomText details a room as the number of its Altos and the label of each, in the room's order, the line the iOS app's list shows under its name") {
  RunFolderFake folder;
  folder.add("music.json", "{\"name\": \"Smalltalk-72 Music System\", \"system\": \"Alto I\", \"drive0\": \"contralto2/Disks/music.dsk\"}");
  folder.add("xmsmall.json", "{\"name\": \"Executive and Smalltalk-76\", \"drive0\": \"contralto2/Disks/xmsmall.dsk\"}");
  const RunCatalogue catalogue(&folder);
  const Room         room = Room::of(RoomJSON::read("music-xmsmall.json", "{\"machines\": [{\"run\": \"music\", \"label\": \"Alto I: Music\"}, {\"run\": \"xmsmall\", \"label\": \"Alto II XM: Smalltalk-76\"}]}"), &catalogue);
  CHECK(RoomText::details(room) == "2 Altos · Alto I: Music · Alto II XM: Smalltalk-76");
}
