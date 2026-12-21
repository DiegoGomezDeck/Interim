package com.consultar.interim.display;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.WordFIFO;

public class DisplayFIFO {

   private static final int FULL_WORDS = 12;

   private WordFIFO _words;

   public DisplayFIFO() {
      _words = new WordFIFO();
   }

   public final boolean isEmpty() {
      return _words.isEmpty();
   }

   public final boolean isFull() {
      return _words.count() >= DisplayFIFO.FULL_WORDS;
   }

   public final void load(short word) {
      _words.load(word);
   }

   public final short take() {
      return _words.take();
   }

   public final void clear() {
      _words.clear();
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeFIFO(_words);
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.readFIFO(_words);
   }

   public void dispose() {
   }

}
