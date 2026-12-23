package com.consultar.interim.orbit;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class BandBuffer {

   public static final int  SCANLINES      = 16;
   public static final int  SCANLINE_WORDS = 256;
   public static final int  SCANLINE_BITS  = BandBuffer.SCANLINE_WORDS * Word16.BITS;
   private static final int WORDS          = BandBuffer.SCANLINES * BandBuffer.SCANLINE_WORDS;
   private static final int BIT_IN_WORD    = 017;
   private static final int LEFTMOST_BIT   = 0100000;

   private short[] _words = new short[4096];

   private static int index(int x, int word) {
      return x * BandBuffer.SCANLINE_WORDS + word;
   }

   public BandBuffer() {
      for (int word = 0; word < BandBuffer.WORDS; word++) {
         _words[word] = (short) 0;
      }
   }

   public final short readAndClear(int x, int word) {
      final short read = _words[BandBuffer.index(x, word)];
      _words[BandBuffer.index(x, word)] = (short) 0;
      return read;
   }

   public final void setBit(int x, int y, boolean bit) {
      final int index = BandBuffer.index(x, y / Word16.BITS);
      final int mask  = BandBuffer.LEFTMOST_BIT >> (y & BandBuffer.BIT_IN_WORD);
      _words[index] = Word16.fromInt(bit ? _words[index] & 0xFFFF | mask : _words[index] & 0xFFFF & ~mask);
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openBlock("words");
      for (int word = 0; word < BandBuffer.WORDS; word++) {
         writer.appendWord(_words[word]);
      }
      writer.closeBlock();
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openBlock("words", BandBuffer.WORDS);
      for (int word = 0; word < BandBuffer.WORDS; word++) {
         _words[word] = reader.nextWord(_words[word]);
      }
      reader.closeBlock();
   }

   public void dispose() {
   }

}
