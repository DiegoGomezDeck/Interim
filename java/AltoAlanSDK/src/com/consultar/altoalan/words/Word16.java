package com.consultar.altoalan.words;

public class Word16 {

   public static final int MASK     = 0xFFFF;
   public static final int SIGN_BIT = 0x8000;
   public static final int MODULUS  = 0x10000;

   public static short fromInt(int value) {
      return (short) (value & Word16.MASK);
   }

   public static short fromUnsignedInt(int value) {
      return (short) (value & Word16.MASK);
   }

   public static short add(short a, short b) {
      return Word16.fromInt((a & 0xFFFF) + (b & 0xFFFF));
   }

   public static boolean carryOfAdd(short a, short b) {
      return (a & 0xFFFF) + (b & 0xFFFF) > Word16.MASK;
   }

   public static short shiftRight(short word, int count) {
      return Word16.fromInt((word & 0xFFFF) >> count);
   }

   public static short shiftLeft(short word, int count) {
      return Word16.fromInt((word & 0xFFFF) << count);
   }

   public static boolean isBelow(short a, short b) {
      return (a & 0xFFFF) < (b & 0xFFFF);
   }

   public static int toSigned(short word) {
      return Word16.isNegative(word) ? (word & 0xFFFF) - Word16.MODULUS : word & 0xFFFF;
   }

   public static boolean isNegative(short word) {
      return (word & 0xFFFF & Word16.SIGN_BIT) != 0;
   }

   public void dispose() {
   }

}
