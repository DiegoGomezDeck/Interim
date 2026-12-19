package com.consultar.interim.disk;

public enum DiskUnit {

   DP0,
   DP1;

   public int getValue() {
      return ordinal();
   }

   public static DiskUnit forValue(final int value) {
      return VALUES[value];
   }

   private static final DiskUnit[] VALUES = values();

}
