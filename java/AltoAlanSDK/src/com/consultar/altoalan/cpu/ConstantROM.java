package com.consultar.altoalan.cpu;

import com.consultar.altoalan.words.Word16;

public class ConstantROM implements ConstantMemory {

   private static final int CONSTANTS    = 256;
   private static final int PROMS        = 4;
   private static final int ADDRESS_BITS = 8;
   private static final int NIBBLE_BITS  = 4;
   private static final int NIBBLE       = 0xF;

   private short[] _constants = new short[256];

   private void assemble(PROMImages proms, ConstantPROMs constantPROMs) {
      for (int address = 0; address < ConstantROM.CONSTANTS; address++) {
         _constants[address] = (short) 0;
      }
      for (int prom = 0; prom < ConstantROM.PROMS; prom++) {
         load(proms, constantPROMs, prom);
      }
   }

   private void load(PROMImages proms, ConstantPROMs constantPROMs, int prom) {
      final String name  = constantPROMs.prom(prom);
      final int    shift = Word16.BITS - ConstantROM.NIBBLE_BITS - ConstantROM.NIBBLE_BITS * prom;
      if (proms.size(name) != ConstantROM.CONSTANTS) {
         throw new RuntimeException("a constant PROM holds 256 nibbles");
      }
      for (int address = 0; address < ConstantROM.CONSTANTS; address++) {
         final int nibble = ConstantROM.reversed(constantPROMs.bits(proms.read(name, ConstantROM.promAddress(address)) & ConstantROM.NIBBLE));
         _constants[address] = Word16.fromUnsignedInt(_constants[address] & 0xFFFF | (nibble << shift));
      }
   }

   private static int reversed(int nibble) {
      int result = 0;
      for (int line = 0; line < ConstantROM.NIBBLE_BITS; line++) {
         result |= ((nibble >>> line) & 1) << (ConstantROM.NIBBLE_BITS - 1 - line);
      }
      return result;
   }

   private static int promAddress(int address) {
      int[] promLineOfBit = { 7, 2, 1, 0, 3, 4, 5, 6 };
      int   result        = 0;
      for (int bit = 0; bit < ConstantROM.ADDRESS_BITS; bit++) {
         result |= ((address >> bit) & 1) << promLineOfBit[bit];
      }
      return result;
   }

   public ConstantROM(PROMImages proms) {
      final AltoIIConstantPROMs altoIIConstantPROMs = new AltoIIConstantPROMs();
      assemble(proms, altoIIConstantPROMs);
   }

   public ConstantROM(PROMImages proms, ConstantPROMs constantPROMs) {
      assemble(proms, constantPROMs);
   }

   @Override
   public short read(int address) {
      return _constants[address];
   }

   public void dispose() {
   }

}
