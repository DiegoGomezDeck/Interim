package com.consultar.altoalan.cpu;

public enum BusSource {

   READ_R,
   LOAD_R,
   NONE,
   TASK_SPECIFIC_3,
   TASK_SPECIFIC_4,
   READ_MD,
   READ_MOUSE,
   READ_DISP;

   public int getValue() {
      return ordinal();
   }

   public static BusSource forValue(final int value) {
      return VALUES[value];
   }

   private static final BusSource[] VALUES = values();

}
