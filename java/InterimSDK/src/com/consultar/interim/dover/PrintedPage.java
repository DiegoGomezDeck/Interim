package com.consultar.interim.dover;

import com.consultar.interim.orbit.BandBuffer;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class PrintedPage {

   public static final int  SCANLINES      = 3500;
   public static final int  SCANLINE_WORDS = BandBuffer.SCANLINE_WORDS;
   private static final int WORDS          = PrintedPage.SCANLINES * PrintedPage.SCANLINE_WORDS;

   private short[] _words = new short[896000];
   private int     _bitsPerInch;

   public PrintedPage() {
      _bitsPerInch = 0;
      clear();
   }

   public PrintedPage(final PrintedPage other) {
      _bitsPerInch = other._bitsPerInch;
      for (int index = 0; index < PrintedPage.WORDS; index++) {
         _words[index] = other._words[index];
      }
   }

   public final void clear() {
      for (int index = 0; index < PrintedPage.WORDS; index++) {
         _words[index] = (short) 0;
      }
   }

   public final short word(int scanLine, int word) {
      return _words[scanLine * PrintedPage.SCANLINE_WORDS + word];
   }

   public final void setWord(int scanLine, int word, short value) {
      if (scanLine < PrintedPage.SCANLINES) {
         _words[scanLine * PrintedPage.SCANLINE_WORDS + word] = value;
      }
   }

   public final int bitsPerInch() {
      return _bitsPerInch;
   }

   public final void setBitsPerInch(int bitsPerInch) {
      _bitsPerInch = bitsPerInch;
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openBlock("words");
      for (int index = 0; index < PrintedPage.WORDS; index++) {
         writer.appendWord(_words[index]);
      }
      writer.closeBlock();
      writer.writeInt("bitsPerInch", _bitsPerInch);
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openBlock("words", PrintedPage.WORDS);
      for (int index = 0; index < PrintedPage.WORDS; index++) {
         _words[index] = reader.nextWord(_words[index]);
      }
      reader.closeBlock();
      _bitsPerInch = reader.readInt("bitsPerInch", _bitsPerInch);
   }

   public void dispose() {
   }

}
