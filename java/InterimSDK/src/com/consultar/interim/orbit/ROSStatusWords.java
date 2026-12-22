package com.consultar.interim.orbit;

public abstract class ROSStatusWords implements ROSInterface {

   private static final int NIBBLES_PER_WORD = 4;
   private static final int NIBBLE_BITS      = 4;
   private static final int LAST_NIBBLE      = 3;
   private static final int NIBBLE           = 017;

   @Override
   public int statusNibble(int address) {
      final int shift = (ROSStatusWords.LAST_NIBBLE - address % ROSStatusWords.NIBBLES_PER_WORD) * ROSStatusWords.NIBBLE_BITS;
      return ((statusWord(address / ROSStatusWords.NIBBLES_PER_WORD) & 0xFFFF) >> shift) & ROSStatusWords.NIBBLE;
   }

   public abstract short statusWord(int word);

   public void dispose() {
   }

}
