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

   public static short lowWordOf(long value) {
      return (short) (value & Word16.MASK);
   }

   public static int lowIntOf(long value) {
      return (int) value;
   }

   public static int lengthOf(final String text) {
      return text.length();
   }

   public static int codeAt(final String text, int index) {
      return (byte) text.charAt(index) & 0xFF;
   }

   public static char characterOf(int code) {
      return (char) code;
   }

   public void dispose() {
   }

}
