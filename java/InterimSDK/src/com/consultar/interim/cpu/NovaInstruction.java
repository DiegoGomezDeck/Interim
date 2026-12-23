package com.consultar.interim.cpu;

import com.consultar.interim.words.Word16;
import com.consultar.interim.words.Word16Field;

public class NovaInstruction {

   private static final int         BUS_0_TO_7    = 0177400;
   private static final int         CY_Z          = 1;
   private static final int         CY_O          = 2;
   private static final int         CY_C          = 3;
   private static final int         SKP           = 1;
   private static final int         SZC           = 2;
   private static final int         SNC           = 3;
   private static final int         SZR           = 4;
   private static final int         SNR           = 5;
   private static final int         SEZ           = 6;
   private static final int         SBN           = 7;
   private static final int         SH_COMPLEMENT = 3;
   private static final Word16Field IR_0          = new Word16Field(15, 1);
   private static final Word16Field IR_1_TO_2     = new Word16Field(13, 2);
   private static final Word16Field IR_1_TO_7     = new Word16Field(8, 7);
   private static final Word16Field IR_3_TO_4     = new Word16Field(11, 2);
   private static final Word16Field IR_6_TO_7     = new Word16Field(8, 2);
   private static final Word16Field IR_8          = new Word16Field(7, 1);
   private static final Word16Field IR_8_TO_9     = new Word16Field(6, 2);
   private static final Word16Field IR_8_TO_15    = new Word16Field(0, 8);
   private static final Word16Field IR_10_TO_11   = new Word16Field(4, 2);
   private static final Word16Field IR_12         = new Word16Field(3, 1);
   private static final Word16Field IR_13_TO_15   = new Word16Field(0, 3);

   public static boolean isArithmetic(short ir) {
      return NovaInstruction.IR_0.isSetIn(ir);
   }

   public static int acs(short ir) {
      return NovaInstruction.IR_1_TO_2.extractFrom(ir);
   }

   public static int acd(short ir) {
      return NovaInstruction.IR_3_TO_4.extractFrom(ir);
   }

   public static boolean isNoLoad(short ir) {
      return NovaInstruction.IR_12.isSetIn(ir);
   }

   public static int shComplement(short ir) {
      return NovaInstruction.SH_COMPLEMENT - NovaInstruction.IR_8_TO_9.extractFrom(ir);
   }

   public static int dispatchAddress(short ir) {
      return NovaInstruction.IR_1_TO_7.extractFrom(ir);
   }

   public static short disp(short ir) {
      final int displacement = NovaInstruction.IR_8_TO_15.extractFrom(ir);
      if (NovaInstruction.IR_6_TO_7.extractFrom(ir) == 0 || !NovaInstruction.IR_8.isSetIn(ir)) {
         return Word16.fromInt(displacement);
      }
      return Word16.fromInt(NovaInstruction.BUS_0_TO_7 | displacement);
   }

   public static boolean skips(short ir, short result, boolean carry) {
      switch (NovaInstruction.IR_13_TO_15.extractFrom(ir)) {
      case NovaInstruction.SKP:
         return true;
      case NovaInstruction.SZC:
         return !carry;
      case NovaInstruction.SNC:
         return carry;
      case NovaInstruction.SZR:
         return (result & 0xFFFF) == 0;
      case NovaInstruction.SNR:
         return (result & 0xFFFF) != 0;
      case NovaInstruction.SEZ:
         return (result & 0xFFFF) == 0 || !carry;
      case NovaInstruction.SBN:
         return (result & 0xFFFF) != 0 && carry;
      default:
         return false;
      }
   }

   public static boolean carryOfCY(short ir, boolean carry) {
      switch (NovaInstruction.IR_10_TO_11.extractFrom(ir)) {
      case NovaInstruction.CY_Z:
         return false;
      case NovaInstruction.CY_O:
         return true;
      case NovaInstruction.CY_C:
         return !carry;
      default:
         return carry;
      }
   }

   public static boolean carryOfFunction(boolean carry, boolean aluc0) {
      return carry != aluc0;
   }

   public void dispose() {
   }

}
