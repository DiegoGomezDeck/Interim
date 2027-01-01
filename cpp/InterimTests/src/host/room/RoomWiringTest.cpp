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

TEST_CASE("RoomWiring counts the sheets of an Alto on its printer, and on its Dover where it has a HyType too, as its sheets are all together") {
  const AltoDevice dover(DeviceKind::DOVER, "Dover");
  const AltoDevice hyType(DeviceKind::HYTYPE, "HyType");
  const RoomWiring wiring = RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null, \"printer\": \"dover\"}, {\"label\": \"Two\", \"drive0\": null, \"utilityPort\": \"hytype\"}, {\"label\": \"Three\", \"drive0\": null, \"printer\": \"dover\", \"utilityPort\": \"hytype\"}]}"));
  CHECK(wiring.countsSheetsOn(dover, 0));
  CHECK(wiring.countsSheetsOn(hyType, 1));
  CHECK(wiring.countsSheetsOn(dover, 2));
  CHECK_FALSE(wiring.countsSheetsOn(hyType, 2));
  CHECK_FALSE(wiring.countsSheetsOn(AltoDevice(DeviceKind::SECOND_DIABLO, "Diablo 31"), 1));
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
  CHECK(wiring.devicesOf(0) == std::vector<AltoDevice>({ AltoDevice(DeviceKind::SECOND_DIABLO, "Diablo 31", 0, "chosen") }));
  CHECK(wiring.devicesOf(1).empty());
}
