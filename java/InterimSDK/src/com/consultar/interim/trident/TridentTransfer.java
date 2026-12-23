package com.consultar.interim.trident;

public enum TridentTransfer {

   NONE,
   READ_COUNT,
   READ_DATA,
   WRITE_COUNT,
   WRITE_START_BIT,
   WRITE_DATA;

   public int getValue() {
      return ordinal();
   }

   public static TridentTransfer forValue(final int value) {
      return VALUES[value];
   }

   private static final TridentTransfer[] VALUES = values();

}
