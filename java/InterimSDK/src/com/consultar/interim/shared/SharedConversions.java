package com.consultar.interim.shared;

public class SharedConversions {

   private static final int FIRST_PRINTABLE = 0x20;

   public static int toIndex(int value) {
      return value;
   }

   public static int toInt(int value) {
      return value;
   }

   public static byte toByte(int value) {
      return (byte) value;
   }

   public static int truncated(double value) {
      return (int) value;
   }

   public static double toDouble(long value) {
      return (double) value;
   }

   public static float toFloat(double value) {
      return (float) value;
   }

   public static boolean isControl(char character) {
      return character >= 0 && character < SharedConversions.FIRST_PRINTABLE;
   }

   public static char charOf(int code) {
      return (char) code;
   }

   public void dispose() {
   }

}
