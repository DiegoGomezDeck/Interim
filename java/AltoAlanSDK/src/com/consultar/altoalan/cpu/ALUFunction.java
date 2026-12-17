package com.consultar.altoalan.cpu;

public enum ALUFunction {

   BUS,
   T,
   BUS_OR_T,
   BUS_AND_T,
   BUS_XOR_T,
   BUS_PLUS_1,
   BUS_MINUS_1,
   BUS_PLUS_T,
   BUS_MINUS_T,
   BUS_MINUS_T_MINUS_1,
   BUS_PLUS_T_PLUS_1,
   BUS_PLUS_SKIP,
   BUS_DOT_T,
   BUS_AND_NOT_T,
   UNDEFINED_16,
   UNDEFINED_17;

   public int getValue() {
      return ordinal();
   }

   public static ALUFunction forValue(final int value) {
      return VALUES[value];
   }

   private static final ALUFunction[] VALUES = values();

}
