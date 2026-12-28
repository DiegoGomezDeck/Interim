#include "SnapshotContents.hpp"


SnapshotContents::SnapshotContents(bool withDisks, bool withPROMs, const SnapshotNotes& notes) :
  _withDisks(withDisks),
  _withPROMs(withPROMs),
  _notes(notes)
{
}

RoomSnapshot SnapshotContents::chosenFrom(const RoomSnapshot& whole, const Room& room, const OriginalPacks& packs) const {
  const RoomSnapshot noted = whole.withNotes(_notes);
  const RoomSnapshot disks = _withDisks ? noted : packs.takenOutOf(noted, room);
  return _withPROMs ? disks : disks.withoutPROMs();
}
