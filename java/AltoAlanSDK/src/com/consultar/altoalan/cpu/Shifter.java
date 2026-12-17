package com.consultar.altoalan.cpu;

import com.consultar.altoalan.words.Word16;

public class Shifter {

   private static final int TO_BIT_0 = 15;
   private static final int BIT_15   = 1;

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

   public final short rotate(SpecialFunction1 f1, short l, boolean carry) {
      switch (f1) {
      case L_LSH_1:
         return Word16.fromInt(shift(f1, l) & 0xFFFF | Word16.bitOf(carry));
      case L_RSH_1:
         return Word16.fromInt(shift(f1, l) & 0xFFFF | Word16.bitOf(carry) << Shifter.TO_BIT_0);
      default:
         return shift(f1, l);
      }
   }

   public final boolean rotatedCarry(SpecialFunction1 f1, short l, boolean carry) {
      switch (f1) {
      case L_LSH_1:
         return Word16.isNegative(l);
      case L_RSH_1:
         return (l & 0xFFFF & Shifter.BIT_15) != 0;
      default:
         return carry;
      }
   }

   public final short magic(SpecialFunction1 f1, short l, short t) {
      switch (f1) {
      case L_LSH_1:
         return rotate(f1, l, Word16.isNegative(t));
      case L_RSH_1:
         return rotate(f1, l, (t & 0xFFFF & Shifter.BIT_15) != 0);
      default:
         return shift(f1, l);
      }
   }

   public void dispose() {
   }

}
