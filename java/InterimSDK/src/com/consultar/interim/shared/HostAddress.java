package com.consultar.interim.shared;

import java.util.stream.IntStream;

public class HostAddress {

   private static final String OCTAL_DIGITS = "01234567";
   private static final String FIRST_TEXT   = "1";
   private static final String LAST_TEXT    = "375";
   private static final int    DIGITS       = 3;
   private static final int    RADIX        = 8;
   public static final int     FIRST        = 01;
   public static final int     LAST         = 0375;

   public static boolean isHostAddress(final String text) {
      if (text.isEmpty() || SharedConversions.toInt(text.length()) > HostAddress.DIGITS
            || IntStream.range(0, text.length())
                  .filter((position) -> HostAddress.OCTAL_DIGITS.indexOf(text.charAt(position)) < 0)
                  .findFirst()
                  .orElse(-1) != -1) {
         return false;
      }
      final int address = HostAddress.of(text);
      return address >= HostAddress.FIRST && address <= HostAddress.LAST;
   }

   public static int of(final String text) {
      return Integer.parseInt(text, HostAddress.RADIX);
   }

   public static String textOf(int address) {
      String text = "";
      int    left = address;
      while (left > 0) {
         text = String.valueOf(left % HostAddress.RADIX) + text;
         left = left / HostAddress.RADIX;
      }
      return text;
   }

   public static String complaintAbout(final String said) {
      return said + ": it is the Alto's Ethernet host address in octal, \"" + HostAddress.FIRST_TEXT + "\" to \"" + HostAddress.LAST_TEXT + "\"";
   }

   public void dispose() {
   }

}
