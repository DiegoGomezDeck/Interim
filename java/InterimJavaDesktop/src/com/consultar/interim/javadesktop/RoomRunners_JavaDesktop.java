package com.consultar.interim.javadesktop;

import com.consultar.interim.host.room.*;
import com.consultar.interim.shared.*;

public class RoomRunners_JavaDesktop {

   private static final int ONE_ALTO = 1;

   public static RoomRunner of(final Room room, final FrameTimers_JavaDesktop timers) {
      if (room.size() > ONE_ALTO) {
         return new LaneThreads_JavaDesktop(room.lanes(), timers);
      }
      return new HostTurns(room.lanes());
   }

}
