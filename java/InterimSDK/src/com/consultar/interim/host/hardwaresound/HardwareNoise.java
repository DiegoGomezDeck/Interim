package com.consultar.interim.host.hardwaresound;

public enum HardwareNoise {

   RUNNING,
   SWITCHED_OFF,
   SEEK,
   DIABLO_44_SEEK,
   STRIKE,
   PRINTING,
   SHEET;

   public int getValue() {
      return ordinal();
   }

   public static HardwareNoise forValue(final int value) {
      return VALUES[value];
   }

   private static final HardwareNoise[] VALUES = values();

}
