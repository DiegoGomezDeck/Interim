package com.consultar.interim.platform.running;

import com.consultar.interim.cpu.PROMImages;
import com.consultar.interim.host.session.InterimSessionHost;
import com.consultar.interim.shared.Room;

public class StartFromScratch implements RoomStart {

   private final String _restricted;

   public StartFromScratch(final String restricted) {
      _restricted = restricted;
   }

   @Override
   public RunSession sessionOf(final Room room, int machine, PROMImages proms, InterimSessionHost host) {
      return new RunSession(room.machine(machine).run(), proms, _restricted, host);
   }

   @Override
   public boolean isFromScratch() {
      return true;
   }

   public void dispose() {
   }

}
