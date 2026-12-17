package com.consultar.altoalan.input;

public enum MouseButton {

   RED,
   BLUE,
   YELLOW;

   public int getValue() {
      return ordinal();
   }

   public static MouseButton forValue(final int value) {
      return VALUES[value];
   }

   private static final MouseButton[] VALUES = values();

}
