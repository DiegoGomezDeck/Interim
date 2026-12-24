package com.consultar.interim.memory;

public enum MemoryOperation {

   NONE,
   LOAD_MD,
   READ_MD,
   LOAD_MAR;

   public int getValue() {
      return ordinal();
   }

   public static MemoryOperation forValue(final int value) {
      return VALUES[value];
   }

   private static final MemoryOperation[] VALUES = values();

}
