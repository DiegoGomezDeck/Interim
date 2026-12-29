package com.consultar.interim.cpu;

import com.consultar.interim.words.Word16;

public class ALU {

   private static final short ZERO = (short) 0;

   private void logic(int word, ALUOutput output) {
      output.hold(Word16.fromInt(word), false);
   }

   private void plus(short a, short b, boolean carryIn, ALUOutput output) {
      output.hold(Word16.addWithCarry(a, b, carryIn), Word16.carryOfAddWithCarry(a, b, carryIn));
   }

   private void minus(short a, short b, boolean carryIn, ALUOutput output) {
      plus(a, Word16.complement(b), carryIn, output);
   }

   public final void execute(ALUFunction aluf, short bus, short t, boolean skip, ALUOutput output) {
      switch (aluf) {
      case BUS:
      case UNDEFINED_16:
      case UNDEFINED_17:
         logic(bus & 0xFFFF, output);
            break;
      case T:
         logic(t & 0xFFFF, output);
            break;
      case BUS_OR_T:
         logic(bus & 0xFFFF | t & 0xFFFF, output);
            break;
      case BUS_AND_T:
      case BUS_DOT_T:
         logic(bus & 0xFFFF & (t & 0xFFFF), output);
            break;
      case BUS_XOR_T:
         logic(bus & 0xFFFF ^ t & 0xFFFF, output);
            break;
      case BUS_PLUS_1:
         plus(bus, ALU.ZERO, true, output);
            break;
      case BUS_MINUS_1:
         minus(bus, ALU.ZERO, false, output);
            break;
      case BUS_PLUS_T:
         plus(bus, t, false, output);
            break;
      case BUS_MINUS_T:
         minus(bus, t, true, output);
            break;
      case BUS_MINUS_T_MINUS_1:
         minus(bus, t, false, output);
            break;
      case BUS_PLUS_T_PLUS_1:
         plus(bus, t, true, output);
            break;
      case BUS_PLUS_SKIP:
         plus(bus, ALU.ZERO, skip, output);
            break;
      case BUS_AND_NOT_T:
         logic(bus & 0xFFFF & ~(t & 0xFFFF), output);
            break;
      default:
         throw new RuntimeException("undefined ALU function");
      }
   }

   public void dispose() {
   }

}
