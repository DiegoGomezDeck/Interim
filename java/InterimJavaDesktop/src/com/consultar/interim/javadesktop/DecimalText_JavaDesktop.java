package com.consultar.interim.javadesktop;

import com.consultar.interim.shared.*;

public class DecimalText_JavaDesktop {

   private static final int  BASE  = 10;
   private static final char POINT = '.';

   private static long scaleOf(final int decimals) {
      long scale = 1;
      for (int decimal = 0; decimal < decimals; decimal++) {
         scale *= BASE;
      }
      return scale;
   }

   public static void appendTo(final StringBuilder text, final double value, final int decimals) {
      final long scale = scaleOf(decimals);
      final long units = (long) SharedMath.round(value * scale);
      text.append(units / scale).append(POINT);
      for (long digit = scale / BASE; digit > 0; digit /= BASE) {
         text.append(Character.forDigit((int) (units / digit % BASE), BASE));
      }
   }

}
