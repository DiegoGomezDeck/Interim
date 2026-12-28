#include "doctest.h"

#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "help/SnapshotNotes.hpp"
#include "platform/TemporaryFolder.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "snapshots/OriginalPacks.hpp"
#include "snapshots/RoomFile.hpp"
#include "snapshots/RoomSnapshot.hpp"
#include "snapshots/SnapshotContents.hpp"

#include <sstream>
#include <string>
#include <vector>


static const size_t        PACK_BYTES = 203 * 24 * 534;
static const RoomFile      ROOM("rooms/packed.json", R"json({"machines": [{"label": "Packed", "drive0": "work.dsk"}]})json");
static const SnapshotNotes NOTES("Ready to go", "Someone");

static RoomSnapshot takenIn(const TemporaryFolder& folder) {
  folder.write("work.dsk", std::string(PACK_BYTES, 'x'));
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  const RunSession     session(ROOM.room().machine(0).run(), &proms, folder.path(), &host);
  return RoomSnapshot(std::vector<MachineSnapshot>{ session.snapshot() }).withRoomFile(ROOM);
}

static bool hasItsDisk(const RoomSnapshot& snapshot) {
  return OriginalPacks::neededBy(snapshot, ROOM.room()).empty();
}

TEST_CASE("SnapshotContents with the disks and the PROMs leave a snapshot whole, with the notes and the room of who saves it") {
  const TemporaryFolder folder;
  const RoomSnapshot    whole  = takenIn(folder);
  const RoomSnapshot    chosen = SnapshotContents(true, true, NOTES).chosenFrom(whole, ROOM.room(), OriginalPacks(folder.path()));
  CHECK((chosen.bytes() == whole.withNotes(NOTES).bytes()));
  CHECK(chosen.roomFile().json() == ROOM.json());
}

TEST_CASE("SnapshotContents without the disks keep only what changed in them, and without the PROMs leave them out, each apart from the other") {
  const TemporaryFolder folder;
  const OriginalPacks   packs(folder.path());
  const RoomSnapshot    whole        = takenIn(folder);
  const RoomSnapshot    withoutDisks = SnapshotContents(false, true, NOTES).chosenFrom(whole, ROOM.room(), packs);
  const RoomSnapshot    withoutPROMs = SnapshotContents(true, false, NOTES).chosenFrom(whole, ROOM.room(), packs);
  const RoomSnapshot    withoutBoth  = SnapshotContents(false, false, NOTES).chosenFrom(whole, ROOM.room(), packs);
  CHECK_FALSE(hasItsDisk(withoutDisks));
  CHECK(withoutDisks.hasPROMs());
  CHECK(hasItsDisk(withoutPROMs));
  CHECK_FALSE(withoutPROMs.hasPROMs());
  CHECK_FALSE(hasItsDisk(withoutBoth));
  CHECK_FALSE(withoutBoth.hasPROMs());
  CHECK(withoutBoth.notes().text() == NOTES.text());
}
