package com.consultar.interim.host.panels;

public enum InfoStyle {

   DESCRIPTION,
   HELP,
   HEADING,
   TEXT,
   FIELD;

   public int getValue() {
      return ordinal();
   }

   public static InfoStyle forValue(final int value) {
      return VALUES[value];
   }

   private static final InfoStyle[] VALUES = values();

}
