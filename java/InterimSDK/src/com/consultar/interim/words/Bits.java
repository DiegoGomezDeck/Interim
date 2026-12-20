package com.consultar.interim.words;

public class Bits {

   public static int reversed(int value, int width) {
      int result = 0;
      for (int bit = 0; bit < width; bit++) {
         result |= ((value >>> bit) & 1) << (width - 1 - bit);
      }
      return result;
   }

   public void dispose() {
   }

}
