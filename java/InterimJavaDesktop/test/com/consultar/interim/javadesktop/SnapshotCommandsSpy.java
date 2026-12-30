package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.platform.snapshots.*;

class SnapshotCommandsSpy implements SnapshotCommands_JavaDesktop {

   static final String PROPOSAL = "two-2026-12-30 10.15";

   final List<String>       calls     = new ArrayList<>();
   final RoomSnapshot       taken     = new RoomSnapshot(List.of());
   final List<RoomSnapshot> saved     = new ArrayList<>();
   String                   refusal   = "";
   String                   unwritten = "";

   @Override
   public RoomSnapshot take() {
      calls.add("take");
      if (!refusal.isEmpty()) {
         throw new IllegalStateException(refusal);
      }
      return taken;
   }

   @Override
   public String proposal() {
      return PROPOSAL;
   }

   @Override
   public void save(final RoomSnapshot whole, final SnapshotContents contents, final String path) {
      calls.add("save " + path);
      if (!unwritten.isEmpty()) {
         throw new IllegalStateException(unwritten);
      }
      saved.add(whole);
   }

}
