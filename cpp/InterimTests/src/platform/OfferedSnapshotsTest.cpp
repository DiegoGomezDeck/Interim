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
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <system_error>
#include <vector>


static const std::string SNAPSHOTS = R"json("snapshots": [{"label": "Absent", "file": "absent.snapshot"}, {"label": "Ready", "file": "ready.snapshot"}, {"label": "Damaged", "file": "damaged.snapshot"}])json";

static Room roomWith(const std::string& controlRAM) {
  return RoomJSON::read("one.json", "{\"drive0\": null, \"controlRAM\": \"" + controlRAM + "\", " + SNAPSHOTS + "}");
}

class RestrictedFolderWithSnapshots {
private:
  const std::filesystem::path _folder;

  static std::filesystem::path newFolder() {
    std::string name = (std::filesystem::temp_directory_path() / "InterimTests-OfferedSnapshots-XXXXXX").string();
    if (mkdtemp(name.data()) == nullptr) {
      throw std::runtime_error("no new folder " + name);
    }
    return name;
  }

  void saveTheRoom() const {
    const PROMImagesFake proms = AltoIIPROMImagesFake::running();
    std::ostringstream   out;
    MillisClockFake      clock;
    ConsoleSessionHost   host(&clock, out);
    const RunSession     session(roomWith("1K").machine(0).run(), &proms, path(), &host);
    RoomSnapshot(std::vector<MachineSnapshot>{ session.snapshot() }).writeTo((_folder / "ready.snapshot").string());
  }

public:
  RestrictedFolderWithSnapshots() :
    _folder(newFolder())
  {
    saveTheRoom();
    std::ofstream(_folder / "damaged.snapshot") << "Interim snapshot, but damaged";
  }

  ~RestrictedFolderWithSnapshots() {
    std::error_code ignored;
    std::filesystem::remove_all(_folder, ignored);
  }

  RestrictedFolderWithSnapshots(const RestrictedFolderWithSnapshots&) = delete;

  RestrictedFolderWithSnapshots& operator=(const RestrictedFolderWithSnapshots&) = delete;

  std::string path() const {
    return _folder.string();
  }

  OfferedSnapshots offeredTo(const Room& room) const {
    const LocalResourceFiles files;
    return OfferedSnapshots(room, path(), &files);
  }

};

TEST_CASE("OfferedSnapshots are the snapshots of a room whose file is there, in the room's order, none refused before it is opened") {
  const RestrictedFolderWithSnapshots folder;
  const OfferedSnapshots              offered = folder.offeredTo(roomWith("1K"));
  REQUIRE(offered.size() == 2);
  CHECK(offered.snapshot(0).label() == "Ready");
  CHECK(offered.snapshot(1).label() == "Damaged");
  CHECK_FALSE(offered.isRefused(0));
  CHECK_FALSE(offered.isRefused(1));
}

TEST_CASE("OfferedSnapshots opens a snapshot of the room's hardware") {
  const RestrictedFolderWithSnapshots folder;
  const Room                          room    = roomWith("1K");
  OfferedSnapshots                    offered = folder.offeredTo(room);
  const std::unique_ptr<RoomSnapshot> opened  = offered.open(0);
  REQUIRE((opened != nullptr));
  CHECK(opened->machinesFor(room).size() == 1);
  CHECK_FALSE(offered.isRefused(0));
}

TEST_CASE("OfferedSnapshots refuses a damaged snapshot and keeps why, and the others can still be opened") {
  const RestrictedFolderWithSnapshots folder;
  OfferedSnapshots                    offered = folder.offeredTo(roomWith("1K"));
  CHECK((offered.open(1) == nullptr));
  CHECK(offered.isRefused(1));
  CHECK(offered.refusal(1) == "the snapshot is damaged");
  CHECK((offered.open(0) != nullptr));
}

TEST_CASE("OfferedSnapshots refuses a snapshot of another hardware than the room's and keeps how it differs") {
  const RestrictedFolderWithSnapshots folder;
  OfferedSnapshots                    offered = folder.offeredTo(roomWith("3K"));
  CHECK((offered.open(0) == nullptr));
  CHECK(offered.refusal(0) == "the Alto 42 of this snapshot has 1K of control RAM, and the room's has 3K of control RAM");
}
