package com.consultar.interim.words;

public class Conversions {

   public static int toUnsignedInt(int value) {
      return value;
   }

   public static int toInt(int value) {
      return value;
   }

   public static short toUnsignedShort(int value) {
      return (short) (value & Word16.MASK);
   }

   public void dispose() {
   }

}
