package com.consultar.interim.platform.running;

import com.consultar.interim.cpu.PROMImages;
import com.consultar.interim.host.session.InterimSessionHost;
import com.consultar.interim.platform.snapshots.RoomSnapshot;
import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.SharedConversions;

public class StartFromSnapshot implements RoomStart {

   private final RoomSnapshot _snapshot;

   public StartFromSnapshot(final RoomSnapshot snapshot) {
      _snapshot = new RoomSnapshot(snapshot);
   }

   @Override
   public RunSession sessionOf(final Room room, int machine, PROMImages proms, InterimSessionHost host) {
      return new RunSession(room.machine(machine).run(), proms, _snapshot.machinesFor(room).get(SharedConversions.toIndex(machine)), host);
   }

   @Override
   public boolean isFromScratch() {
      return false;
   }

   public void dispose() {
   }

}
