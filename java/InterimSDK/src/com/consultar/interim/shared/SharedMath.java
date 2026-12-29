package com.consultar.interim.shared;

public class SharedMath {

   public static double round(double value) {
      final double size    = Math.abs(value);
      final double whole   = Math.floor(size);
      final double rounded = size - whole >= 0.5 ? whole + 1 : whole;
      return value < 0 ? -rounded : rounded;
   }

   public static int roundToInt(double value) {
      return SharedConversions.truncated(SharedMath.round(value));
   }

   public void dispose() {
   }

}
