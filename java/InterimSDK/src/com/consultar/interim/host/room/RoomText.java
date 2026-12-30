package com.consultar.interim.host.room;

import com.consultar.interim.shared.Room;

public class RoomText {

   public static String altos(final Room room) {
      return String.valueOf(room.size()) + " Altos";
   }

   public static String help(final Room room) {
      return room.size() == 1 ? room.machine(0).run().help() : room.help();
   }

   public void dispose() {
   }

}
