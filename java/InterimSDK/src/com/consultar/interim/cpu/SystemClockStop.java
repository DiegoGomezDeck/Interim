package com.consultar.interim.cpu;

public enum SystemClockStop {

   NONE,
   PENDING,
   SPENT_IN_MEMORY_WAIT;

   public int getValue() {
      return ordinal();
   }

   public static SystemClockStop forValue(final int value) {
      return VALUES[value];
   }

   private static final SystemClockStop[] VALUES = values();

}
