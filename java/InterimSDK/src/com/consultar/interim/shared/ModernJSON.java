package com.consultar.interim.shared;

import java.util.stream.IntStream;

public class ModernJSON {

   private static final String MODERN           = "modern";
   private static final String NO_LABEL         = "";
   private static final String LABEL_START      = "Modern, ";
   private static final String DIGITS           = "0123456789";
   private static final int    DIGITS_OF_A_YEAR = 4;

   private static boolean isAYear(final String text) {
      return SharedConversions.toInt(text.length()) == ModernJSON.DIGITS_OF_A_YEAR && IntStream.range(0, text.length())
            .filter((position) -> ModernJSON.DIGITS.indexOf(text.charAt(position)) < 0)
            .findFirst()
            .orElse(-1) == -1;
   }

   public static String readLabel(final String owner, final FlatJSONObject object) {
      if (!object.has(ModernJSON.MODERN)) {
         return ModernJSON.NO_LABEL;
      }
      if (!object.hasText(ModernJSON.MODERN) || !ModernJSON.isAYear(object.text(ModernJSON.MODERN))) {
         throw new IllegalArgumentException(
               owner + " says " + ModernJSON.MODERN + " " + object.said(ModernJSON.MODERN) + ": it is the year its program was written, as \"2026\"");
      }
      return ModernJSON.LABEL_START + object.text(ModernJSON.MODERN);
   }

   public void dispose() {
   }

}
