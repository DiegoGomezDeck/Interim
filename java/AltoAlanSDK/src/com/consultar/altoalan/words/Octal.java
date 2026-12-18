package com.consultar.altoalan.words;

public class Octal {

   private static final int RADIX = 8;

   private static String digit(int value) {
      return String.valueOf(value);
   }

   public static String text(int value) {
      if (value < Octal.RADIX) {
         return Octal.digit(value);
      }
      return Octal.text(value / Octal.RADIX) + Octal.digit(value % Octal.RADIX);
   }

   public void dispose() {
   }

}
