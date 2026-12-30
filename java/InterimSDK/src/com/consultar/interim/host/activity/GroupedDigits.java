package com.consultar.interim.host.activity;

public class GroupedDigits {

   private static final int THOUSAND = 1000;
   private static final int DIGITS   = 3;

   private static String padded(final String digits) {
      String text = "";
      for (int place = digits.length(); place < GroupedDigits.DIGITS; place++) {
         text += "0";
      }
      return text + digits;
   }

   public static String of(int number) {
      final String last = String.valueOf(number % GroupedDigits.THOUSAND);
      return number < GroupedDigits.THOUSAND ? last : GroupedDigits.of(number / GroupedDigits.THOUSAND) + "," + GroupedDigits.padded(last);
   }

   public void dispose() {
   }

}
