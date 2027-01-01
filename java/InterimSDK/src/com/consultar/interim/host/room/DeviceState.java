package com.consultar.interim.host.room;

public enum DeviceState {

   OFF,
   EMPTY,
   READY;

   public int getValue() {
      return ordinal();
   }

   public static DeviceState forValue(final int value) {
      return VALUES[value];
   }

   private static final DeviceState[] VALUES = values();

}
