package com.consultar.altoalan.cpu;

public class AltoIIMicrocodePROMs implements MicrocodePROMs {

   private static final int PROMS       = 8;
   private static final int NIBBLES     = 1024;
   private static final int NIBBLE_BITS = 4;

   @Override
   public int proms() {
      return AltoIIMicrocodePROMs.PROMS;
   }

   @Override
   public String prom(int index) {
      switch (index) {
      case 0:
         return "U55";
      case 1:
         return "U64";
      case 2:
         return "U65";
      case 3:
         return "U63";
      case 4:
         return "U53";
      case 5:
         return "U60";
      case 6:
         return "U61";
      default:
         return "U62";
      }
   }

   @Override
   public int nibbles() {
      return AltoIIMicrocodePROMs.NIBBLES;
   }

   @Override
   public int firstAddress(int index) {
      return 0;
   }

   @Override
   public int firstBit(int index) {
      return AltoIIMicrocodePROMs.NIBBLE_BITS * index;
   }

   public void dispose() {
   }

}
