#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "fakes/AltoIIPROMFolderFake.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "files/InstalledPROMs.hpp"
#include "files/LocalResourceFiles.hpp"
#include "platform/TemporaryFolder.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "snapshots/OfferedSnapshots.hpp"
#include "snapshots/OriginalPacks.hpp"
#include "snapshots/RoomFile.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <memory>
#include <sstream>
#include <string>
#include <vector>


static const std::string SNAPSHOTS = R"json("snapshots": [{"label": "Absent", "file": "absent.snapshot"}, {"label": "Ready", "file": "ready.snapshot"}, {"label": "Damaged", "file": "damaged.snapshot"}])json";

static std::string jsonWith(const std::string& controlRAM) {
  return "{\"drive0\": null, \"controlRAM\": \"" + controlRAM + "\", " + SNAPSHOTS + "}";
}

static Room roomWith(const std::string& controlRAM) {
  return RoomJSON::read("one.json", jsonWith(controlRAM));
}

static void saveSnapshotsIn(const TemporaryFolder& folder) {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  const RunSession     session(roomWith("1K").machine(0).run(), &proms, folder.path(), &host);
  RoomSnapshot(std::vector<MachineSnapshot>{ session.snapshot() }).writeTo(folder.file("ready.snapshot"));
  folder.write("damaged.snapshot", "Interim snapshot, but damaged");
}

static OfferedSnapshots offeredTo(const Room& room, const TemporaryFolder& folder) {
  const LocalResourceFiles files;
  saveSnapshotsIn(folder);
  return OfferedSnapshots(room, folder.path(), OriginalPacks(folder.path()), InstalledPROMs("nowhere", folder.file("proms")), &files);
}

TEST_CASE("OfferedSnapshots are the snapshots of a room whose file is there, in the room's order, none refused before it is opened") {
  const TemporaryFolder  folder;
  const OfferedSnapshots offered = offeredTo(roomWith("1K"), folder);
  REQUIRE(offered.size() == 2);
  CHECK(offered.snapshot(0).label() == "Ready");
  CHECK(offered.snapshot(1).label() == "Damaged");
  CHECK(offered.file(1) == folder.file("damaged.snapshot"));
  CHECK_FALSE(offered.isRefused(0));
  CHECK_FALSE(offered.isRefused(1));
}

TEST_CASE("OfferedSnapshots opens a snapshot of the room's hardware") {
  const TemporaryFolder               folder;
  const Room                          room    = roomWith("1K");
  OfferedSnapshots                    offered = offeredTo(room, folder);
  const std::unique_ptr<RoomSnapshot> opened  = offered.open(0);
  REQUIRE((opened != nullptr));
  CHECK(opened->machinesFor(room).size() == 1);
  CHECK_FALSE(offered.isRefused(0));
}

TEST_CASE("OfferedSnapshots refuses a damaged snapshot and keeps why, and the others can still be opened") {
  const TemporaryFolder folder;
  OfferedSnapshots      offered = offeredTo(roomWith("1K"), folder);
  CHECK((offered.open(1) == nullptr));
  CHECK(offered.isRefused(1));
  CHECK(offered.refusal(1) == "the snapshot is damaged");
  CHECK((offered.open(0) != nullptr));
}

TEST_CASE("OfferedSnapshots refuses a snapshot of another hardware than the room's and keeps how it differs") {
  const TemporaryFolder folder;
  OfferedSnapshots      offered = offeredTo(roomWith("3K"), folder);
  CHECK((offered.open(0) == nullptr));
  CHECK(offered.refusal(0) == "the Alto 42 of this snapshot has 1K of control RAM, and the room's has 3K of control RAM");
}

TEST_CASE("OfferedSnapshots opens a snapshot that carries its room though the hardware of today's is another") {
  const TemporaryFolder folder;
  OfferedSnapshots      offered = offeredTo(roomWith("3K"), folder);
  RoomSnapshot(folder.file("ready.snapshot")).withRoomFile(RoomFile("runs/one.json", jsonWith("1K"))).writeTo(folder.file("ready.snapshot"));
  const std::unique_ptr<RoomSnapshot> opened = offered.open(0);
  REQUIRE((opened != nullptr));
  CHECK(opened->roomOr(roomWith("3K")).machine(0).run().controlRAM() == "1K");
  CHECK_FALSE(offered.isRefused(0));
}

static const RoomFile WITH_A_DISK("runs/disk.json", R"json({"drive0": "work.dsk", "snapshots": [{"label": "Light", "file": "light.snapshot"}]})json");

static void saveWithoutItsDiskIn(const TemporaryFolder& folder) {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  const Room           room  = WITH_A_DISK.room();
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  folder.write("work.dsk", std::string(203 * 24 * 534, 'x'));
  const RunSession     session(room.machine(0).run(), &proms, folder.path(), &host);
  OriginalPacks(folder.path()).takenOutOf(RoomSnapshot({ session.snapshot() }), room).writeTo(folder.file("light.snapshot"));
}

TEST_CASE("OfferedSnapshots gives back whole the disks a snapshot does not carry, and refuses it without them") {
  const TemporaryFolder    folder;
  const LocalResourceFiles files;
  saveWithoutItsDiskIn(folder);
  OfferedSnapshots                    offered(WITH_A_DISK.room(), folder.path(), OriginalPacks(folder.path()), InstalledPROMs("nowhere", folder.file("proms")), &files);
  const std::unique_ptr<RoomSnapshot> opened = offered.open(0);
  REQUIRE((opened != nullptr));
  CHECK(opened->machinesFor(WITH_A_DISK.room())[0].hasPack(DiskUnit::DP0));
  std::filesystem::remove(folder.file("work.dsk"));
  CHECK((offered.open(0) == nullptr));
  CHECK(offered.refusal(0) == "the disk work.dsk is not here, and this snapshot does not carry it whole");
}

TEST_CASE("OfferedSnapshots refuses a snapshot without its PROMs when they are not here either, and opens it where they are") {
  const TemporaryFolder    folder;
  const LocalResourceFiles files;
  const Room               room = roomWith("1K");
  saveSnapshotsIn(folder);
  AltoIIPROMFolderFake::writeRunning(folder.file("proms"));
  RoomSnapshot(folder.file("ready.snapshot")).withoutPROMs().writeTo(folder.file("ready.snapshot"));
  OfferedSnapshots without(room, folder.path(), OriginalPacks(folder.path()), InstalledPROMs("nowhere", "nowhere"), &files);
  OfferedSnapshots with(room, folder.path(), OriginalPacks(folder.path()), InstalledPROMs("nowhere", folder.file("proms")), &files);
  CHECK((without.open(0) == nullptr));
  CHECK(without.refusal(0) == "the ROMs of the Alto II XM are not here, and this snapshot does not carry them");
  CHECK((with.open(0) != nullptr));
}
