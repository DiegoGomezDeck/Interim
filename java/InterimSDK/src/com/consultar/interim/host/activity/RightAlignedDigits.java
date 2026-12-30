package com.consultar.interim.host.activity;

public class RightAlignedDigits {

   public static final String FIGURE_SPACE = "\u2007";

   public static String of(final String digits, int digitsWide) {
      String text = "";
      for (int place = digits.length(); place < digitsWide; place++) {
         text += RightAlignedDigits.FIGURE_SPACE;
      }
      return text + digits;
   }

   public void dispose() {
   }

}
