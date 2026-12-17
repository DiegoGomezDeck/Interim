package com.consultar.altoalan.cpu;

import com.consultar.altoalan.words.Word16;

public class Shifter {

   public final short shift(SpecialFunction1 f1, short l) {
      switch (f1) {
      case L_LSH_1:
         return Word16.shiftLeft(l, 1);
      case L_RSH_1:
         return Word16.shiftRight(l, 1);
      case L_LCY_8:
         return Word16.cycleLeft(l, 8);
      default:
         return l;
      }
   }

   public void dispose() {
   }

}
