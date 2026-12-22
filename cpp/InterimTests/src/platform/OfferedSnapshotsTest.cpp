#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "files/LocalResourceFiles.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "snapshots/OfferedSnapshots.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>


static const std::string SNAPSHOTS = R"json("snapshots": [{"label": "Absent", "file": "absent.snapshot"}, {"label": "Ready", "file": "ready.snapshot"}, {"label": "Damaged", "file": "damaged.snapshot"}])json";

static Room roomWith(const std::string& controlRAM) {
  return RoomJSON::read("one.json", "{\"drive0\": null, \"controlRAM\": \"" + controlRAM + "\", " + SNAPSHOTS + "}");
}

static std::string restrictedWithSnapshots() {
  const std::filesystem::path folder = std::filesystem::temp_directory_path() / "InterimTests-OfferedSnapshots";
  const PROMImagesFake        proms  = AltoIIPROMImagesFake::running();
  std::ostringstream          out;
  MillisClockFake             clock;
  ConsoleSessionHost          host(&clock, out);
  const RunSession            session(roomWith("1K").machine(0).run(), &proms, folder.string(), &host);
  std::filesystem::create_directories(folder);
  RoomSnapshot(std::vector<MachineSnapshot>{ session.snapshot() }).writeTo((folder / "ready.snapshot").string());
  std::ofstream(folder / "damaged.snapshot") << "Interim snapshot, but damaged";
  return folder.string();
}

static OfferedSnapshots offeredTo(const Room& room) {
  const LocalResourceFiles files;
  return OfferedSnapshots(room, restrictedWithSnapshots(), &files);
}

TEST_CASE("OfferedSnapshots are the snapshots of a room whose file is there, in the room's order, none refused before it is opened") {
  const OfferedSnapshots offered = offeredTo(roomWith("1K"));
  REQUIRE(offered.size() == 2);
  CHECK(offered.snapshot(0).label() == "Ready");
  CHECK(offered.snapshot(1).label() == "Damaged");
  CHECK_FALSE(offered.isRefused(0));
  CHECK_FALSE(offered.isRefused(1));
}

TEST_CASE("OfferedSnapshots opens a snapshot of the room's hardware") {
  const Room                          room    = roomWith("1K");
  OfferedSnapshots                    offered = offeredTo(room);
  const std::unique_ptr<RoomSnapshot> opened  = offered.open(0);
  REQUIRE((opened != nullptr));
  CHECK(opened->machinesFor(room).size() == 1);
  CHECK_FALSE(offered.isRefused(0));
}

TEST_CASE("OfferedSnapshots refuses a damaged snapshot and keeps why, and the others can still be opened") {
  OfferedSnapshots offered = offeredTo(roomWith("1K"));
  CHECK((offered.open(1) == nullptr));
  CHECK(offered.isRefused(1));
  CHECK(offered.refusal(1) == "the snapshot is damaged");
  CHECK((offered.open(0) != nullptr));
}

TEST_CASE("OfferedSnapshots refuses a snapshot of another hardware than the room's and keeps how it differs") {
  OfferedSnapshots offered = offeredTo(roomWith("3K"));
  CHECK((offered.open(0) == nullptr));
  CHECK(offered.refusal(0) == "the Alto 42 of this snapshot has 1K of control RAM, and the room's has 3K of control RAM");
}
