package com.consultar.interim.memory;

import com.consultar.interim.words.Conversions;
import com.consultar.interim.words.Word16;

public class HammingCode {

   private static final int A75             = 0x48911122;
   private static final int A76             = 0x92244448;
   private static final int A86             = 0x24488891;
   private static final int A64             = 0x71E30000;
   private static final int A85             = 0x0000C3C7;
   private static final int A66             = 0x0FE00000;
   private static final int A84             = 0x00003FC0;
   private static final int A63             = 0x001FC000;
   private static final int A87             = 0x0000003F;
   private static final int A65             = 0xED380000;
   private static final int A74             = 0x000265B4;
   private static final int PARITY_BIT_SIZE = 1;
   private static final int DATA_BITS       = 32;
   private static final int LAST_DATA_BIT   = 31;

   private static int odd(int doubleWord, int chip) {
      return HammingCode.oddParity(doubleWord & chip);
   }

   private static int even(int doubleWord, int chip) {
      return HammingCode.odd(doubleWord, chip) ^ 1;
   }

   private static int oddParity(int value) {
      final int one    = 1;
      int       folded = value;
      for (int shift = Word16.BITS; shift > 0; shift /= 2) {
         folded ^= folded >>> shift;
      }
      return Conversions.toInt(folded & one);
   }

   private static int hammingCode(int doubleWord) {
      final int hc0 = HammingCode.odd(doubleWord, HammingCode.A75) ^ HammingCode.even(doubleWord, HammingCode.A76);
      final int hc1 = HammingCode.even(doubleWord, HammingCode.A86) ^ HammingCode.even(doubleWord, HammingCode.A76);
      final int hc2 = HammingCode.odd(doubleWord, HammingCode.A64) ^ HammingCode.even(doubleWord, HammingCode.A85);
      final int hc3 = HammingCode.odd(doubleWord, HammingCode.A66) ^ HammingCode.even(doubleWord, HammingCode.A84);
      final int hc4 = HammingCode.odd(doubleWord, HammingCode.A63) ^ HammingCode.even(doubleWord, HammingCode.A84);
      final int hc5 = HammingCode.even(doubleWord, HammingCode.A87);
      return (hc0 << 5) | (hc1 << 4) | (hc2 << 3) | (hc3 << 2) | (hc4 << 1) | hc5;
   }

   private static int parityBit(int doubleWord) {
      return HammingCode.odd(doubleWord, HammingCode.A65) ^ HammingCode.even(doubleWord, HammingCode.A74);
   }

   public static final int NO_BAD_BIT = -1;

   public static short checkBits(int doubleWord) {
      return Word16.fromInt((HammingCode.hammingCode(doubleWord) << HammingCode.PARITY_BIT_SIZE) | HammingCode.parityBit(doubleWord));
   }

   public static int syndrome(int doubleWord, short checkBits) {
      return HammingCode.hammingCode(doubleWord) ^ ((checkBits & 0xFFFF) >> HammingCode.PARITY_BIT_SIZE);
   }

   public static boolean parityError(int doubleWord, short checkBits) {
      return (HammingCode.oddParity(doubleWord) ^ HammingCode.oddParity(checkBits & 0xFFFF)) == 1;
   }

   public static int badBit(int syndrome) {
      int[] syntab = { 38, 37, 36, HammingCode.NO_BAD_BIT, 35, HammingCode.NO_BAD_BIT, 18, HammingCode.NO_BAD_BIT, 34, 29, 14, HammingCode.NO_BAD_BIT,
            7, HammingCode.NO_BAD_BIT, 22, HammingCode.NO_BAD_BIT, 33, 27, 12, HammingCode.NO_BAD_BIT, 5, HammingCode.NO_BAD_BIT, 20,
            HammingCode.NO_BAD_BIT, 2, 31, 16, HammingCode.NO_BAD_BIT, 9, HammingCode.NO_BAD_BIT, 24, HammingCode.NO_BAD_BIT, 32, 26, 11,
            HammingCode.NO_BAD_BIT, 4, HammingCode.NO_BAD_BIT, 19, HammingCode.NO_BAD_BIT, 1, 30, 15, HammingCode.NO_BAD_BIT, 8,
            HammingCode.NO_BAD_BIT, 23, HammingCode.NO_BAD_BIT, 0, 28, 13, HammingCode.NO_BAD_BIT, 6, HammingCode.NO_BAD_BIT, 21,
            HammingCode.NO_BAD_BIT, 3, HammingCode.NO_BAD_BIT, 17, HammingCode.NO_BAD_BIT, 10, HammingCode.NO_BAD_BIT, 25, HammingCode.NO_BAD_BIT };
      return syntab[syndrome];
   }

   public static int corrected(int doubleWord, short checkBits) {
      final int one = 1;
      final int bit = HammingCode.badBit(HammingCode.syndrome(doubleWord, checkBits));
      if (!HammingCode.parityError(doubleWord, checkBits) || bit == HammingCode.NO_BAD_BIT || bit >= HammingCode.DATA_BITS) {
         return doubleWord;
      }
      return doubleWord ^ one << (HammingCode.LAST_DATA_BIT - bit);
   }

   public void dispose() {
   }

}
