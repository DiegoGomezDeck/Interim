package com.consultar.interim.host.room;

public enum DeviceWork {

   IDLE,
   TAKING_IN,
   GIVING_OUT,
   COLLIDING;

   public int getValue() {
      return ordinal();
   }

   public static DeviceWork forValue(final int value) {
      return VALUES[value];
   }

   private static final DeviceWork[] VALUES = values();

}
