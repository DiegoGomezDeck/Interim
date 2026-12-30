package com.consultar.interim.platform.running;

import com.consultar.interim.cpu.PROMImages;
import com.consultar.interim.host.session.InterimSessionHost;
import com.consultar.interim.shared.Room;

public interface RoomStart {

   void dispose();

   RunSession sessionOf(final Room room, int machine, PROMImages proms, InterimSessionHost host);

   boolean isFromScratch();

}
