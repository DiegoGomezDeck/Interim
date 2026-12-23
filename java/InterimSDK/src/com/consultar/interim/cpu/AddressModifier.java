package com.consultar.interim.cpu;

import com.consultar.interim.words.Word16;
import com.consultar.interim.words.Word16Field;

public class AddressModifier {

   private static final Word16Field BUS_6_TO_15 = new Word16Field(0, 10);
   public static final int          NONE        = 0;
   public static final int          NEXT_6      = 010;
   public static final int          NEXT_7      = 4;

   public final int modify(SpecialFunction2 f2, short bus, short shifterOutput, boolean aluc0) {
      switch (f2) {
      case BUS_EQUALS_ZERO:
         return Word16.bitOf((bus & 0xFFFF) == 0);
      case SH_LESS_THAN_ZERO:
         return Word16.bitOf(Word16.isNegative(shifterOutput));
      case SH_EQUALS_ZERO:
         return Word16.bitOf((shifterOutput & 0xFFFF) == 0);
      case BUS:
         return AddressModifier.BUS_6_TO_15.extractFrom(bus);
      case ALUCY:
         return Word16.bitOf(aluc0);
      default:
         return AddressModifier.NONE;
      }
   }

   public void dispose() {
   }

}
