package com.consultar.interim.shared;

public class SharedConversions {

   public static int toIndex(int value) {
      return value;
   }

   public static int toInt(int value) {
      return value;
   }

   public static int truncated(double value) {
      return (int) value;
   }

   public static double toDouble(long value) {
      return (double) value;
   }

   public static int codeOf(char character) {
      return (byte) character & 0xFF;
   }

   public static char charOf(int code) {
      return (char) code;
   }

   public void dispose() {
   }

}
