#include "doctest.h"

#include "disk/DiskRecord.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "platform/TemporaryFolder.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "snapshots/OriginalPacks.hpp"
#include "snapshots/RoomFile.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>


static const int      PACK_BYTES = 203 * 24 * 534;
static const RoomFile ROOM("rooms/packed.json", R"json({"machines": [{"label": "Packed", "drive0": "work.dsk", "trident0": "blank T-80"}]})json");

class PackedRoom {
private:
  const PROMImagesFake _proms;
  std::ostringstream   _out;
  MillisClockFake      _clock;
  ConsoleSessionHost   _host;
  RunSession           _session;

public:
  explicit PackedRoom(const TemporaryFolder& folder) :
    _proms(AltoIIPROMImagesFake::running()),
    _out(),
    _clock(),
    _host(&_clock, _out),
    _session(ROOM.room().machine(0).run(), &_proms, folder.path(), &_host)
  {
  }

  RoomSnapshot snapshotWith(unsigned short written) const {
    DiskPackFile    work(_session.pack(DiskUnit::DP0)->bytes());
    TridentPackFile trident(PackGeometry::T80);
    MachineSnapshot machine = _session.snapshot();
    work.write(7, 1, 3, DiskRecord::DATA, 5, written);
    trident.write(100, 2, 4, DiskRecord::LABEL, 1, written);
    machine.addPack(DiskUnit::DP0, work);
    machine.addTridentPack(0, trident);
    return RoomSnapshot({ machine }).withRoomFile(ROOM);
  }
};

static void writeWorkIn(const TemporaryFolder& folder, char fill) {
  folder.write("work.dsk", std::string((size_t) PACK_BYTES, fill));
}

static const MachineSnapshot& onlyMachineOf(const RoomSnapshot& snapshot) {
  return snapshot.machinesFor(ROOM.room())[0];
}

TEST_CASE("OriginalPacks take out of a snapshot what its packs have as the originals do, and put it back from them") {
  const TemporaryFolder folder;
  writeWorkIn(folder, 'x');
  const OriginalPacks originals(folder.path());
  const RoomSnapshot  whole   = PackedRoom(folder).snapshotWith(0123456);
  const RoomSnapshot  lighter = RoomSnapshot(originals.takenOutOf(whole, ROOM.room()).bytes());
  const RoomSnapshot  again   = originals.putBackIn(lighter, ROOM.room());
  CHECK((onlyMachineOf(lighter).pack(DiskUnit::DP0) == nullptr));
  CHECK((onlyMachineOf(lighter).tridentPack(0) == nullptr));
  CHECK(lighter.roomFile().json() == ROOM.json());
  CHECK((OriginalPacks::neededBy(lighter, ROOM.room()) == std::vector<std::string>{ "work.dsk" }));
  CHECK(OriginalPacks::neededBy(again, ROOM.room()).empty());
  CHECK((again.bytes() == whole.bytes()));
}

TEST_CASE("OriginalPacks put back in a snapshot the packs of the room it carries, not those that the room has today") {
  const RoomFile        saved("rooms/one.json", R"json({"machines": [{"label": "One", "drive0": "work.dsk"}]})json");
  const RoomFile        today("rooms/one.json", R"json({"machines": [{"label": "One", "drive0": "newer.dsk"}]})json");
  const PROMImagesFake  proms = AltoIIPROMImagesFake::running();
  const TemporaryFolder folder;
  const OriginalPacks   originals(folder.path());
  std::ostringstream    out;
  MillisClockFake       clock;
  ConsoleSessionHost    host(&clock, out);
  writeWorkIn(folder, 'x');
  const RunSession   session(saved.room().machine(0).run(), &proms, folder.path(), &host);
  const RoomSnapshot whole   = RoomSnapshot(std::vector<MachineSnapshot>{ session.snapshot() }).withRoomFile(saved);
  const RoomSnapshot lighter = originals.takenOutOf(whole, saved.room());
  REQUIRE_FALSE(OriginalPacks::neededBy(lighter, saved.room()).empty());
  CHECK((originals.putBackIn(lighter, today.room()).bytes() == whole.bytes()));
}

TEST_CASE("OriginalPacks leave a snapshot with its packs whole as it is, and leave whole in it the pack whose original is not there") {
  const TemporaryFolder folder;
  writeWorkIn(folder, 'x');
  const OriginalPacks originals(folder.path());
  const RoomSnapshot  whole = PackedRoom(folder).snapshotWith(0123456);
  CHECK((originals.putBackIn(whole, ROOM.room()).bytes() == whole.bytes()));
  std::filesystem::remove(folder.file("work.dsk"));
  CHECK((onlyMachineOf(originals.takenOutOf(whole, ROOM.room())).pack(DiskUnit::DP0) != nullptr));
}

TEST_CASE("OriginalPacks say which pack a snapshot does not carry is not there, or is not the one it was saved with") {
  const TemporaryFolder folder;
  writeWorkIn(folder, 'x');
  const OriginalPacks originals(folder.path());
  const RoomSnapshot  lighter = originals.takenOutOf(PackedRoom(folder).snapshotWith(0123456), ROOM.room());
  writeWorkIn(folder, 'y');
  CHECK_THROWS_WITH_AS(originals.putBackIn(lighter, ROOM.room()), "the disk work.dsk here is not the one this snapshot was saved with", std::runtime_error);
  std::filesystem::remove(folder.file("work.dsk"));
  CHECK_THROWS_WITH_AS(originals.putBackIn(lighter, ROOM.room()), "the disk work.dsk is not here, and this snapshot does not carry it whole", std::runtime_error);
}
