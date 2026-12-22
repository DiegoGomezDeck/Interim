package com.consultar.interim.dover;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class PrintedPage {

   public static final int  SCANLINES      = 3500;
   public static final int  SCANLINE_WORDS = 256;
   private static final int WORDS          = PrintedPage.SCANLINES * PrintedPage.SCANLINE_WORDS;

   private short[] _words = new short[896000];
   private int     _bitsPerInch;

   public PrintedPage() {
      _bitsPerInch = 0;
      clear();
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
      _words[scanLine * PrintedPage.SCANLINE_WORDS + word] = value;
   }

   public final int bitsPerInch() {
      return _bitsPerInch;
   }

   public final void setBitsPerInch(int bitsPerInch) {
      _bitsPerInch = bitsPerInch;
   }

   public final void saveTo(SnapshotWriter writer) {
      for (int index = 0; index < PrintedPage.WORDS; index++) {
         writer.writeWord(_words[index]);
      }
      writer.writeInt(_bitsPerInch);
   }

   public final void restoreFrom(SnapshotReader reader) {
      for (int index = 0; index < PrintedPage.WORDS; index++) {
         _words[index] = reader.readWord();
      }
      _bitsPerInch = reader.readInt();
   }

   public void dispose() {
   }

}
