package com.consultar.interim.javadesktop;

import com.consultar.interim.host.screen.*;

class FrameHash {

   private static final int FNV_OFFSET = 0x811C9DC5;
   private static final int FNV_PRIME  = 0x01000193;
   private static final int BYTE       = 0xFF;
   private static final int BYTE_BITS  = 8;

   private int _hash = FNV_OFFSET;

   static int of(final AltoScreen screen) {
      final FrameHash hash = new FrameHash();
      for (int scanline = 0; scanline < screen.height(); scanline++) {
         for (int word = 0; word < screen.scanlineWords(); word++) {
            hash.addWord16(screen.word(scanline, word));
         }
      }
      return hash.hash();
   }

   private void addByte(final int value) {
      _hash = (_hash ^ (value & BYTE)) * FNV_PRIME;
   }

   void addWord16(final short word) {
      addByte(word >> BYTE_BITS);
      addByte(word);
   }

   int hash() {
      return _hash;
   }

}
