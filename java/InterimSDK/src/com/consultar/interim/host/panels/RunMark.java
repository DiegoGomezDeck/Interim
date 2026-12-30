package com.consultar.interim.host.panels;

public enum RunMark {

   PLAIN,
   CODE,
   UNLIT_LAMP,
   LIT_LAMP;

   public int getValue() {
      return ordinal();
   }

   public static RunMark forValue(final int value) {
      return VALUES[value];
   }

   private static final RunMark[] VALUES = values();

}
