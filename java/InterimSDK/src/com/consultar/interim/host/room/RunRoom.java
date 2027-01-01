package com.consultar.interim.host.room;

import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.RoomJSON;
import com.consultar.interim.shared.Run;
import com.consultar.interim.shared.RunFolder;

public class RunRoom {

   public static Room of(RunFolder folder, final Run run) {
      final Room written = RoomJSON.read(run.file(), folder.text(run.file()));
      return new Room(run).withEntry(written.entry()).withSnapshots(written.snapshots()).withSetup(written.setup());
   }

   public void dispose() {
   }

}
