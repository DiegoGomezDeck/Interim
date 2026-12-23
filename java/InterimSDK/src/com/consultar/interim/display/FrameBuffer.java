package com.consultar.interim.display;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class FrameBuffer {

   public static final int    WIDTH          = 606;
   public static final int    HEIGHT         = 808;
   public static final int    SCANLINE_WORDS = 38;
   private static final int   WORDS          = FrameBuffer.HEIGHT * FrameBuffer.SCANLINE_WORDS;
   private static final short BLACK          = (short) 0177777;
   private static final short LEFTMOST_BIT   = (short) 0100000;
   private static final int   HALF_BITS      = 8;
   private static final int   LOW_HALF       = 0377;
   private static final int   BIT_PAIR       = 3;

   private short[] _words = new short[30704];

   private static int index(int scanline, int word) {
      return scanline * FrameBuffer.SCANLINE_WORDS + word;
   }

   private static short stretch(int half) {
      int stretched = 0;
      for (int bit = 0; bit < FrameBuffer.HALF_BITS; bit++) {
         if (((half >> bit) & 1) != 0) {
            stretched |= FrameBuffer.BIT_PAIR << (2 * bit);
         }
      }
      return Word16.fromInt(stretched);
   }

   private void merge(int scanline, int word, short bits, boolean inverse) {
      final int i = FrameBuffer.index(scanline, word);
      _words[i] = Word16.fromInt(inverse ? _words[i] & 0xFFFF & ~(bits & 0xFFFF) : _words[i] & 0xFFFF | bits & 0xFFFF);
   }

   public FrameBuffer() {
      for (int i = 0; i < FrameBuffer.WORDS; i++) {
         _words[i] = FrameBuffer.BLACK;
      }
   }

   public final short word(int scanline, int word) {
      return _words[FrameBuffer.index(scanline, word)];
   }

   public final boolean isBlack(int x, int y) {
      return (word(y, x / Word16.BITS) & 0xFFFF & (Word16.shiftRight(FrameBuffer.LEFTMOST_BIT, x % Word16.BITS) & 0xFFFF)) != 0;
   }

   public final void drawWord(int scanline, int word, short black) {
      _words[FrameBuffer.index(scanline, word)] = black;
   }

   public final void drawLowResWord(int scanline, int word, short black) {
      drawWord(scanline, 2 * word, FrameBuffer.stretch((black & 0xFFFF) >> FrameBuffer.HALF_BITS));
      drawWord(scanline, 2 * word + 1, FrameBuffer.stretch(black & 0xFFFF & FrameBuffer.LOW_HALF));
   }

   public final void drawCursor(int scanline, int x, short cursor, boolean inverse) {
      final int word  = x / Word16.BITS;
      final int shift = x % Word16.BITS;
      merge(scanline, word, Word16.shiftRight(cursor, shift), inverse);
      if (shift != 0 && word + 1 < FrameBuffer.SCANLINE_WORDS) {
         merge(scanline, word + 1, Word16.shiftLeft(cursor, Word16.BITS - shift), inverse);
      }
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openBlock("words");
      for (int i = 0; i < FrameBuffer.WORDS; i++) {
         writer.appendWord(_words[i]);
      }
      writer.closeBlock();
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openBlock("words", FrameBuffer.WORDS);
      for (int i = 0; i < FrameBuffer.WORDS; i++) {
         _words[i] = reader.nextWord(_words[i]);
      }
      reader.closeBlock();
   }

   public void dispose() {
   }

}
