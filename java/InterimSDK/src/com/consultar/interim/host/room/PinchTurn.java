package com.consultar.interim.host.room;

public enum PinchTurn {

   NONE,
   APART,
   TOGETHER;

   public int getValue() {
      return ordinal();
   }

   public static PinchTurn forValue(final int value) {
      return VALUES[value];
   }

   private static final PinchTurn[] VALUES = values();

}
