package com.consultar.altoalan.cpu;

import com.consultar.altoalan.words.Octal;

public class AltoIMicrocodePROMs implements MicrocodePROMs {

   private static final int PAGES            = 4;
   private static final int NIBBLES_PER_WORD = 8;
   private static final int NIBBLES          = 0400;
   private static final int NIBBLE_BITS      = 4;

   private static int page(int index) {
      return index / AltoIMicrocodePROMs.NIBBLES_PER_WORD;
   }

   private static int nibble(int index) {
      return index % AltoIMicrocodePROMs.NIBBLES_PER_WORD;
   }

   @Override
   public int proms() {
      return AltoIMicrocodePROMs.PAGES * AltoIMicrocodePROMs.NIBBLES_PER_WORD;
   }

   @Override
   public String prom(int index) {
      return Octal.text(AltoIMicrocodePROMs.page(index)) + Octal.text(AltoIMicrocodePROMs.nibble(index)) + "_23.BIN";
   }

   @Override
   public int nibbles() {
      return AltoIMicrocodePROMs.NIBBLES;
   }

   @Override
   public int firstAddress(int index) {
      return AltoIMicrocodePROMs.NIBBLES * AltoIMicrocodePROMs.page(index);
   }

   @Override
   public int firstBit(int index) {
      return AltoIMicrocodePROMs.NIBBLE_BITS * AltoIMicrocodePROMs.nibble(index);
   }

   public void dispose() {
   }

}
