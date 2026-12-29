#include "doctest.h"

#include "RoomJSON.hpp"
#include "room/RoomWiring.hpp"

#include <vector>


TEST_CASE("RoomWiring says which Altos of a room are on its cable and which devices each has, and leaves lanes for them") {
  const RoomWiring wiring = RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null, \"hostAddress\": \"1\"}, {\"label\": \"Two\", \"drive0\": null, \"printer\": \"dover\"}]}"));
  CHECK(wiring.machines() == 2);
  CHECK(wiring.isOnTheCable(0));
  CHECK_FALSE(wiring.isOnTheCable(1));
  CHECK(wiring.devicesOf(0).empty());
  CHECK(wiring.devicesOf(1) == std::vector<AltoDevice>({ AltoDevice(DeviceKind::DOVER, "Dover") }));
  CHECK_FALSE(wiring.isEmpty());
  CHECK(wiring.lanes().above() > 0);
  CHECK(wiring.lanes().below() > 0);
}

TEST_CASE("RoomWiring leaves no lane for a cable no Alto is on, nor for devices no Alto has") {
  const RoomWiring wiring = RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null}, {\"label\": \"Two\", \"drive0\": null}]}"));
  CHECK(wiring.isEmpty());
  CHECK_FALSE(wiring.hasCable());
  CHECK_FALSE(wiring.hasDevices());
  CHECK(wiring.lanes().height() == 0);
  CHECK(RoomWiring::none().lanes().height() == 0);
}

TEST_CASE("RoomWiring of a room whose Altos have other packs than its file says has the devices of those packs, on the same cable") {
  const Room       room = RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null, \"hostAddress\": \"1\"}, {\"label\": \"Two\", \"drive0\": null}]}");
  std::vector<Run> runs;
  runs.push_back(room.machine(0).run().withPacks("", "chosen.dsk"));
  runs.push_back(room.machine(1).run());
  const RoomWiring wiring = RoomWiring::of(room, runs);
  CHECK(wiring.isOnTheCable(0));
  CHECK_FALSE(wiring.isOnTheCable(1));
  CHECK(wiring.devicesOf(0) == std::vector<AltoDevice>({ AltoDevice(DeviceKind::SECOND_DIABLO, "Second Diablo") }));
  CHECK(wiring.devicesOf(1).empty());
}
