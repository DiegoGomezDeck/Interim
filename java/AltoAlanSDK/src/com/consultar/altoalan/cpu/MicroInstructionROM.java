package com.consultar.altoalan.cpu;

public class MicroInstructionROM implements MicroInstructionMemory {

   private static final int WORDS             = 1024;
   private static final int WORD_BITS         = 32;
   private static final int NIBBLE_BITS       = 4;
   private static final int NIBBLE            = 0xF;
   private static final int F1_HIGH_ORDER_BIT = 0x00080000;
   private static final int F2_HIGH_ORDER_BIT = 0x00008000;
   private static final int LOAD_L_BIT        = 0x00000400;

   private int[]              _words        = new int[1024];
   private MicroInstruction[] _instructions = new MicroInstruction[1024];

   private void assemble(PROMImages proms, MicrocodePROMs microcodePROMs) {
      final int fromErasedPROMs = ~(MicroInstructionROM.F1_HIGH_ORDER_BIT | MicroInstructionROM.F2_HIGH_ORDER_BIT | MicroInstructionROM.LOAD_L_BIT);
      for (int address = 0; address < MicroInstructionROM.WORDS; address++) {
         _words[address] = fromErasedPROMs;
      }
      for (int prom = 0; prom < microcodePROMs.proms(); prom++) {
         load(proms, microcodePROMs, prom);
      }
      for (int address = 0; address < MicroInstructionROM.WORDS; address++) {
         _instructions[address] = new MicroInstruction(_words[address]);
      }
   }

   private void load(PROMImages proms, MicrocodePROMs microcodePROMs, int prom) {
      final String name    = microcodePROMs.prom(prom);
      final int    nibbles = microcodePROMs.nibbles();
      final int    first   = microcodePROMs.firstAddress(prom);
      final int    shift   = MicroInstructionROM.WORD_BITS - MicroInstructionROM.NIBBLE_BITS - microcodePROMs.firstBit(prom);
      if (proms.size(name) != nibbles) {
         throw new RuntimeException("a microcode PROM holds " + String.valueOf(nibbles) + " nibbles");
      }
      for (int address = 0; address < nibbles; address++) {
         final int nibble = proms.read(name, ~address & (nibbles - 1)) & MicroInstructionROM.NIBBLE;
         _words[first + address] ^= nibble << shift;
      }
   }

   public MicroInstructionROM(PROMImages proms) {
      final AltoIIMicrocodePROMs altoIIMicrocodePROMs = new AltoIIMicrocodePROMs();
      assemble(proms, altoIIMicrocodePROMs);
   }

   public MicroInstructionROM(PROMImages proms, MicrocodePROMs microcodePROMs) {
      assemble(proms, microcodePROMs);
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
