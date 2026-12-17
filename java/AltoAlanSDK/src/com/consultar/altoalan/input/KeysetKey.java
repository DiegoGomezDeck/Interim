package com.consultar.altoalan.input;

public enum KeysetKey {

   KEY_0,
   KEY_1,
   KEY_2,
   KEY_3,
   KEY_4;

   public int getValue() {
      return ordinal();
   }

   public static KeysetKey forValue(final int value) {
      return VALUES[value];
   }

   private static final KeysetKey[] VALUES = values();

}
