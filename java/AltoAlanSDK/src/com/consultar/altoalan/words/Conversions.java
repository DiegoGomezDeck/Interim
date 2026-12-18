package com.consultar.altoalan.words;

public class Conversions {

   private static final int UNSIGNED_SHORT_MASK = 0xFFFF;

   public static int toUnsignedInt(int value) {
      return value;
   }

   public static int toInt(int value) {
      return value;
   }

   public static short toUnsignedShort(int value) {
      return (short) (value & Conversions.UNSIGNED_SHORT_MASK);
   }

   public void dispose() {
   }

}
