package com.consultar.altoalan.cpu;

public class MicroInstructionROM implements MicroInstructionMemory {

   private static final int WORDS             = 1024;
   private static final int WORD_BITS         = 32;
   private static final int NIBBLE_BITS       = 4;
   private static final int NIBBLE            = 0xF;
   private static final int F1_HIGH_ORDER_BIT = 0x00080000;
   private static final int F2_HIGH_ORDER_BIT = 0x00008000;
   private static final int LOAD_L_BIT        = 0x00000400;
   private static final int BITS_0_TO_3       = 0;
   private static final int BITS_4_TO_7       = 4;
   private static final int BITS_8_TO_11      = 8;
   private static final int BITS_12_TO_15     = 12;
   private static final int BITS_16_TO_19     = 16;
   private static final int BITS_20_TO_23     = 20;
   private static final int BITS_24_TO_27     = 24;
   private static final int BITS_28_TO_31     = 28;

   private int[]              _words        = new int[1024];
   private MicroInstruction[] _instructions = new MicroInstruction[1024];

   private void load(PROMImages proms, final String prom, int firstBit) {
      if (proms.size(prom) != MicroInstructionROM.WORDS) {
         throw new RuntimeException("a microcode PROM holds 1024 nibbles");
      }
      for (int address = 0; address < MicroInstructionROM.WORDS; address++) {
         final int nibble = proms.read(prom, MicroInstructionROM.promAddress(address)) & MicroInstructionROM.NIBBLE;
         _words[address] ^= nibble << (MicroInstructionROM.WORD_BITS - MicroInstructionROM.NIBBLE_BITS - firstBit);
      }
   }

   private static int promAddress(int address) {
      return ~address & (MicroInstructionROM.WORDS - 1);
   }

   public MicroInstructionROM(PROMImages proms) {
      final int fromErasedPROMs = ~(MicroInstructionROM.F1_HIGH_ORDER_BIT | MicroInstructionROM.F2_HIGH_ORDER_BIT | MicroInstructionROM.LOAD_L_BIT);
      for (int address = 0; address < MicroInstructionROM.WORDS; address++) {
         _words[address] = fromErasedPROMs;
      }
      load(proms, "U55", MicroInstructionROM.BITS_0_TO_3);
      load(proms, "U64", MicroInstructionROM.BITS_4_TO_7);
      load(proms, "U65", MicroInstructionROM.BITS_8_TO_11);
      load(proms, "U63", MicroInstructionROM.BITS_12_TO_15);
      load(proms, "U53", MicroInstructionROM.BITS_16_TO_19);
      load(proms, "U60", MicroInstructionROM.BITS_20_TO_23);
      load(proms, "U61", MicroInstructionROM.BITS_24_TO_27);
      load(proms, "U62", MicroInstructionROM.BITS_28_TO_31);
      for (int address = 0; address < MicroInstructionROM.WORDS; address++) {
         _instructions[address] = new MicroInstruction(_words[address]);
      }
   }

   public void dispose() {
      for (int address = 0; address < MicroInstructionROM.WORDS; address++) {
         if (_instructions[address] != null) {
            _instructions[address].dispose();
         }
      }
   }

   public final int word(int address) {
      return _words[address];
   }

   @Override
   public MicroInstruction read(int address) {
      return _instructions[address];
   }

}
