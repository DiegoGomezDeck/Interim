package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;

public class NamedSnapshotsJSON {

   private static final String NONE      = "";
   private static final String SNAPSHOTS = "snapshots";
   private static final String LABEL     = "label";
   private static final String NAME      = "name";
   private static final String FILE_PATH = "file";
   private static final String HELP      = "help";

   private static NamedSnapshot snapshot(final String owner, final FlatJSONObject snapshot, int index) {
      if (!snapshot.hasText(NamedSnapshotsJSON.LABEL) || !snapshot.hasText(NamedSnapshotsJSON.FILE_PATH)) {
         throw new IllegalArgumentException(
               owner + " has snapshot " + String.valueOf(index + 1) + " without a label or a file: a snapshot has both, as strings");
      }
      return new NamedSnapshot(snapshot.text(NamedSnapshotsJSON.LABEL),
            snapshot.textOr(NamedSnapshotsJSON.NAME, snapshot.text(NamedSnapshotsJSON.LABEL)), snapshot.text(NamedSnapshotsJSON.FILE_PATH),
            snapshot.textOr(NamedSnapshotsJSON.HELP, NamedSnapshotsJSON.NONE));
   }

   public static List<NamedSnapshot> read(final String owner, final FlatJSONObject object) {
      ArrayList<NamedSnapshot> snapshots = new ArrayList<>();
      if (!object.has(NamedSnapshotsJSON.SNAPSHOTS)) {
         return snapshots;
      }
      if (!object.isList(NamedSnapshotsJSON.SNAPSHOTS)) {
         throw new IllegalArgumentException(owner + " says " + NamedSnapshotsJSON.SNAPSHOTS + " " + object.said(NamedSnapshotsJSON.SNAPSHOTS)
               + ": it is a list of snapshots, each with a label and a file");
      }
      final List<FlatJSONObject> listed = object.list(NamedSnapshotsJSON.SNAPSHOTS);
      for (int index = 0; index < SharedConversions.toInt(listed.size()); index++) {
         snapshots.add(NamedSnapshotsJSON.snapshot(owner, listed.get(SharedConversions.toIndex(index)), index));
      }
      return snapshots;
   }

   public void dispose() {
   }

}
