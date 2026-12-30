package com.consultar.interim.host.room;

public enum RoomStop {

   OVERVIEW,
   WHOLE_PIXELS,
   FILL,
   ALONE;

   public int getValue() {
      return ordinal();
   }

   public static RoomStop forValue(final int value) {
      return VALUES[value];
   }

   private static final RoomStop[] VALUES = values();

}
