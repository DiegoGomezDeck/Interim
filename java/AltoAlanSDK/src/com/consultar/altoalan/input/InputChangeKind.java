package com.consultar.altoalan.input;

public enum InputChangeKind {

   KEY,
   MOUSE_BUTTON,
   KEYSET_KEY;

   public int getValue() {
      return ordinal();
   }

   public static InputChangeKind forValue(final int value) {
      return VALUES[value];
   }

   private static final InputChangeKind[] VALUES = values();

}
