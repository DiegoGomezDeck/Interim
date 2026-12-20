package com.consultar.interim.microcode;

public enum Task {

   EMULATOR,
   UNUSED_1,
   UNUSED_2,
   UNUSED_3,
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
   UNUSED_17;

   public int getValue() {
      return ordinal();
   }

   public static Task forValue(final int value) {
      return VALUES[value];
   }

   private static final Task[] VALUES = values();

}
