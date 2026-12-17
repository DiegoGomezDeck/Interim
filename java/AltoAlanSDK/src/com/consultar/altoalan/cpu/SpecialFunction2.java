package com.consultar.altoalan.cpu;

public enum SpecialFunction2 {

   NONE,
   BUS_EQUALS_ZERO,
   SH_LESS_THAN_ZERO,
   SH_EQUALS_ZERO,
   BUS,
   ALUCY,
   LOAD_MD,
   CONSTANT,
   TASK_SPECIFIC_10,
   TASK_SPECIFIC_11,
   TASK_SPECIFIC_12,
   TASK_SPECIFIC_13,
   TASK_SPECIFIC_14,
   TASK_SPECIFIC_15,
   TASK_SPECIFIC_16,
   TASK_SPECIFIC_17;

   public int getValue() {
      return ordinal();
   }

   public static SpecialFunction2 forValue(final int value) {
      return VALUES[value];
   }

   private static final SpecialFunction2[] VALUES = values();

}
