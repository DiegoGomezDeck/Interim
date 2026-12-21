package com.consultar.interim.snapshot;

import com.consultar.interim.words.Conversions;
import com.consultar.interim.words.Word16;
import com.consultar.interim.words.WordFIFO;

public class SnapshotReader {

   private static final int LONG_WORDS = 4;

   private final Snapshot _snapshot;
   private int            _next;

   public SnapshotReader(Snapshot snapshot) {
      _snapshot = snapshot;
      _next     = 0;
   }

   public final boolean isAtEnd() {
      return _next == _snapshot.size();
   }

   public final short readWord() {
      if (isAtEnd()) {
         throw new RuntimeException("the snapshot has no more words");
      }
      final short word = _snapshot.word(_next);
      _next++;
      return word;
   }

   public final boolean readBool() {
      return (readWord() & 0xFFFF) != 0;
   }

   public final int readInt() {
      final int high = Word16.toSigned(readWord());
      final int low  = readWord() & 0xFFFF;
      return high * Word16.MODULUS + low;
   }

   public final long readLong() {
      long value = Word16.toSigned(readWord());
      for (int word = 1; word < SnapshotReader.LONG_WORDS; word++) {
         value = value * Word16.MODULUS + (readWord() & 0xFFFF);
      }
      return value;
   }

   public final String readText() {
      final int length = readInt();
      String    text   = "";
      for (int index = 0; index < length; index++) {
         text += Conversions.characterOf(readWord() & 0xFFFF);
      }
      return text;
   }

   public final void readFIFO(WordFIFO fifo) {
      final int count = readInt();
      WordFIFO  cells = new WordFIFO();
      for (int index = 0; index < WordFIFO.CAPACITY; index++) {
         cells.load(readWord());
      }
      fifo.clear();
      for (int cell = 0; cell < WordFIFO.CAPACITY; cell++) {
         fifo.load(cells.word((cell + count) % WordFIFO.CAPACITY));
      }
      for (int taken = count; taken < WordFIFO.CAPACITY; taken++) {
         fifo.take();
      }
   }

   public void dispose() {
   }

}
