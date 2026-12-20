package com.consultar.interim.cpu;

import com.consultar.interim.words.Word16;

public class ALU {

   private static final short ZERO = (short) 0;

   private ALUOutput logic(int word) {
      return new ALUOutput(Word16.fromInt(word), false);
   }

   private ALUOutput plus(short a, short b, boolean carryIn) {
      return new ALUOutput(Word16.addWithCarry(a, b, carryIn), Word16.carryOfAddWithCarry(a, b, carryIn));
   }

   private ALUOutput minus(short a, short b, boolean carryIn) {
      return plus(a, Word16.complement(b), carryIn);
   }

   public final boolean defines(ALUFunction aluf) {
      return aluf != ALUFunction.UNDEFINED_16 && aluf != ALUFunction.UNDEFINED_17;
   }

   public final ALUOutput execute(ALUFunction aluf, short bus, short t, boolean skip) {
      switch (aluf) {
      case BUS:
         return logic(bus & 0xFFFF);
      case T:
         return logic(t & 0xFFFF);
      case BUS_OR_T:
         return logic(bus & 0xFFFF | t & 0xFFFF);
      case BUS_AND_T:
      case BUS_DOT_T:
         return logic(bus & 0xFFFF & (t & 0xFFFF));
      case BUS_XOR_T:
         return logic(bus & 0xFFFF ^ t & 0xFFFF);
      case BUS_PLUS_1:
         return plus(bus, ALU.ZERO, true);
      case BUS_MINUS_1:
         return minus(bus, ALU.ZERO, false);
      case BUS_PLUS_T:
         return plus(bus, t, false);
      case BUS_MINUS_T:
         return minus(bus, t, true);
      case BUS_MINUS_T_MINUS_1:
         return minus(bus, t, false);
      case BUS_PLUS_T_PLUS_1:
         return plus(bus, t, true);
      case BUS_PLUS_SKIP:
         return plus(bus, ALU.ZERO, skip);
      case BUS_AND_NOT_T:
         return logic(bus & 0xFFFF & ~(t & 0xFFFF));
      default:
         throw new RuntimeException("undefined ALU function");
      }
   }

   public void dispose() {
   }

}
