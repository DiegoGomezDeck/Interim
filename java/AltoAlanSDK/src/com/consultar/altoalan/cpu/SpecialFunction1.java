package com.consultar.altoalan.cpu;

public enum SpecialFunction1 {

   NONE,
   LOAD_MAR,
   TASK,
   BLOCK,
   L_LSH_1,
   L_RSH_1,
   L_LCY_8,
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

   public static SpecialFunction1 forValue(final int value) {
      return VALUES[value];
   }

   private static final SpecialFunction1[] VALUES = values();

}
