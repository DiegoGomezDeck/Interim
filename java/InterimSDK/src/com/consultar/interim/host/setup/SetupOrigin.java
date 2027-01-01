package com.consultar.interim.host.setup;

public enum SetupOrigin {

   YOURS,
   PROPOSED,
   LAST_DEMO,
   INTERIM;

   public int getValue() {
      return ordinal();
   }

   public static SetupOrigin forValue(final int value) {
      return VALUES[value];
   }

   private static final SetupOrigin[] VALUES = values();

}
