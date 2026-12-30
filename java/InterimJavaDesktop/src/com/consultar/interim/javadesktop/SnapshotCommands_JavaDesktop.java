package com.consultar.interim.javadesktop;

import com.consultar.interim.platform.snapshots.*;

public interface SnapshotCommands_JavaDesktop {

   RoomSnapshot take();

   String proposal();

   void save(RoomSnapshot whole, SnapshotContents contents, String path);

}
