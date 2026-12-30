package com.consultar.interim.javadesktop;

import java.time.*;
import com.consultar.interim.platform.snapshots.*;

public class RoomSnapshotCommands_JavaDesktop implements SnapshotCommands_JavaDesktop {

   private final RunArgument_JavaDesktop _argument;
   private final RoomSnapshots           _snapshots;

   public RoomSnapshotCommands_JavaDesktop(final RunArgument_JavaDesktop argument, final RoomSnapshots snapshots) {
      _argument  = argument;
      _snapshots = snapshots;
   }

   @Override
   public RoomSnapshot take() {
      return _snapshots.take().withRoomFile(_argument.file());
   }

   @Override
   public void save(final RoomSnapshot whole, final SnapshotContents contents, final String path) {
      contents.chosenFrom(whole, _argument.room(), new OriginalPacks(_argument.restricted())).writeTo(path);
   }

   @Override
   public String proposal() {
      return SnapshotProposal_JavaDesktop.of(_argument.demo(), LocalDateTime.now());
   }

}
