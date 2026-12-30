package com.consultar.interim.platform.snapshots;

import com.consultar.interim.host.help.SnapshotNotes;
import com.consultar.interim.shared.Room;

public class SnapshotContents {

   private final boolean       _withDisks;
   private final boolean       _withPROMs;
   private final SnapshotNotes _notes;

   public SnapshotContents(boolean withDisks, boolean withPROMs, final SnapshotNotes notes) {
      _withDisks = withDisks;
      _withPROMs = withPROMs;
      _notes     = notes;
   }

   public final RoomSnapshot chosenFrom(final RoomSnapshot whole, final Room room, final OriginalPacks packs) {
      final RoomSnapshot noted = whole.withNotes(_notes);
      final RoomSnapshot disks = _withDisks ? new RoomSnapshot(noted) : packs.takenOutOf(noted, room);
      return _withPROMs ? new RoomSnapshot(disks) : disks.withoutPROMs();
   }

   public void dispose() {
   }

}
