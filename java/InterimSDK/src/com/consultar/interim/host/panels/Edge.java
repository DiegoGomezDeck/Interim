package com.consultar.interim.host.panels;

public enum Edge {

   BOTTOM,
   LEFT,
   RIGHT;

   public int getValue() {
      return ordinal();
   }

   public static Edge forValue(final int value) {
      return VALUES[value];
   }

   private static final Edge[] VALUES = values();

}
