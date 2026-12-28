#ifndef SnapshotContents_hpp
#define SnapshotContents_hpp

#include "Room.hpp"
#include "help/SnapshotNotes.hpp"
#include "snapshots/OriginalPacks.hpp"
#include "snapshots/RoomSnapshot.hpp"


class SnapshotContents {
private:
  const bool          _withDisks;
  const bool          _withPROMs;
  const SnapshotNotes _notes;

public:
  SnapshotContents(bool withDisks, bool withPROMs, const SnapshotNotes& notes);

  RoomSnapshot chosenFrom(const RoomSnapshot& whole, const Room& room, const OriginalPacks& packs) const;

};


#endif
