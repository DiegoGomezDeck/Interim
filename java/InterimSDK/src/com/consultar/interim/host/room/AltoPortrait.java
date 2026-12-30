package com.consultar.interim.host.room;

public enum AltoPortrait {

   SCREEN,
   WITH_KEYBOARD,
   WHOLE;

   public int getValue() {
      return ordinal();
   }

   public static AltoPortrait forValue(final int value) {
      return VALUES[value];
   }

   private static final AltoPortrait[] VALUES = values();

}
