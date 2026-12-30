package com.consultar.interim.host.room;

import java.util.List;

public interface RoomRunner {

   void dispose();

   RoomLock lock();

   void start(final List<SteppedMachine> stepped, final List<CycledMachine> cycled, RoomClock clock);

   void frame();

   void awaitSilence();

   void stop();

}
