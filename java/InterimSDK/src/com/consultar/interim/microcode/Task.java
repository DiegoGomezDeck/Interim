package com.consultar.interim.microcode;

public enum Task {

   EMULATOR,
   UNUSED_1,
   UNUSED_2,
   TRIDENT_OUTPUT,
   KSEC,
   UNUSED_5,
   UNUSED_6,
   ETHER,
   MRT,
   DWT,
   CURT,
   DHT,
   DVT,
   PART,
   KWD,
   TRIDENT_INPUT;

   public int getValue() {
      return ordinal();
   }

   public static Task forValue(final int value) {
      return VALUES[value];
   }

   private static final Task[] VALUES = values();

}
