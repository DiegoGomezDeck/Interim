package com.consultar.altoalan.cpu;

public enum MicroInstructionBank {

   ROM0,
   RAM0,
   RAM1,
   RAM2;

   public int getValue() {
      return ordinal();
   }

   public static MicroInstructionBank forValue(final int value) {
      return VALUES[value];
   }

   private static final MicroInstructionBank[] VALUES = values();

}
