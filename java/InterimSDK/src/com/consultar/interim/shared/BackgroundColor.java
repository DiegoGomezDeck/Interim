package com.consultar.interim.shared;

import java.util.stream.IntStream;

public class BackgroundColor {

   private static final String HEXADECIMAL_DIGITS = "0123456789abcdefABCDEF";
   private static final char   MARK               = '#';
   private static final int    LENGTH             = 7;
   private static final int    DIGITS             = 2;
   private static final int    RADIX              = 16;
   private static final int    RED                = 1;
   private static final int    GREEN              = 3;
   private static final int    BLUE               = 5;
   private static final int    RED_WEIGHT         = 299;
   private static final int    GREEN_WEIGHT       = 587;
   private static final int    BLUE_WEIGHT        = 114;
   private static final int    LIGHTEST           = 255000;

   private final String _text;

   private static boolean isHexadecimal(final String digits) {
      return IntStream.range(0, digits.length())
            .filter((position) -> BackgroundColor.HEXADECIMAL_DIGITS.indexOf(digits.charAt(position)) < 0)
            .findFirst()
            .orElse(-1) == -1;
   }

   private int componentAt(int position) {
      final int start = SharedConversions.toIndex(position);
      return Integer.parseInt(_text.substring(start, start + BackgroundColor.DIGITS), BackgroundColor.RADIX);
   }

   public static final String BLACK = "#000000";
   public static final String GRAY  = "#808080";

   public static boolean isBackgroundColor(final String text) {
      return SharedConversions.toInt(text.length()) == BackgroundColor.LENGTH && text.charAt(0) == BackgroundColor.MARK
            && BackgroundColor.isHexadecimal(text.substring(1));
   }

   public static String complaintAbout(final String said) {
      return said + ": it is a color written \"#rrggbb\", in hexadecimal";
   }

   public BackgroundColor(final String text) {
      _text = text;
   }

   public final int red() {
      return componentAt(BackgroundColor.RED);
   }

   public final int green() {
      return componentAt(BackgroundColor.GREEN);
   }

   public final int blue() {
      return componentAt(BackgroundColor.BLUE);
   }

   public final boolean isLight() {
      return BackgroundColor.RED_WEIGHT * red() + BackgroundColor.GREEN_WEIGHT * green()
            + BackgroundColor.BLUE_WEIGHT * blue() >= BackgroundColor.LIGHTEST / 2;
   }

   public void dispose() {
   }

}
