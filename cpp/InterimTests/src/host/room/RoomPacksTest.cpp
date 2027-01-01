#include "doctest.h"

#include "RoomJSON.hpp"
#include "room/RoomPacks.hpp"

#include <string>
#include <vector>


static Room twoAltos() {
  return RoomJSON::read("two.json", R"json({"name": "Two", "machines": [
  {"label": "Left", "hostAddress": "101", "drive0": "packs/games.dsk44"}, {"label": "Right", "hostAddress": "102", "drive0": "packs/diag.dsk"}]})json");
}

static std::vector<std::string> drivesOf(const RoomPacks& packs, int machine) {
  const RoomWiring         wiring = packs.wiring();
  std::vector<std::string> drives;
  for (const AltoDevice& device : wiring.devicesOf(machine)) {
    drives.push_back(device.name() + " with " + device.pack());
  }
  return drives;
}

TEST_CASE("RoomPacks wires each Alto with the packs of its run until one changes") {
  const RoomPacks packs(twoAltos());
  CHECK(drivesOf(packs, 0) == std::vector<std::string>{ "Diablo 44 with games" });
  CHECK(drivesOf(packs, 1) == std::vector<std::string>{ "Diablo 31 with diag" });
}

TEST_CASE("RoomPacks wires the Alto whose pack changed with the new one, in a drive of its model, and leaves the others") {
  RoomPacks packs(twoAltos());
  packs.change(0, DiskUnit::DP0, "damaged.dsk");
  CHECK(drivesOf(packs, 0) == std::vector<std::string>{ "Diablo 31 with damaged" });
  CHECK(drivesOf(packs, 1) == std::vector<std::string>{ "Diablo 31 with diag" });
}

TEST_CASE("RoomPacks wires a second drive once it holds a pack") {
  RoomPacks packs(twoAltos());
  packs.change(1, DiskUnit::DP1, "blank.dsk44");
  CHECK(drivesOf(packs, 1) == std::vector<std::string>{ "Diablo 31 with diag", "Diablo 44 with blank" });
}
