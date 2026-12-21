package com.consultar.interim.snapshot;

import com.consultar.interim.words.Conversions;
import com.consultar.interim.words.Word16;
import com.consultar.interim.words.WordFIFO;

public class SnapshotWriter {

   private static final int LONG_WORDS = 4;

   private final Snapshot _snapshot;

   public SnapshotWriter(Snapshot snapshot) {
      _snapshot = snapshot;
   }

   public final void writeWord(short word) {
      _snapshot.append(word);
   }

   public final void writeBool(boolean flag) {
      writeWord(Word16.fromInt(Word16.bitOf(flag)));
   }

   public final void writeInt(int value) {
      writeWord(Conversions.toUnsignedShort(value >> Word16.BITS));
      writeWord(Conversions.toUnsignedShort(value));
   }

   public final void writeLong(long value) {
      for (int word = SnapshotWriter.LONG_WORDS - 1; word >= 0; word--) {
         writeWord(Conversions.lowWordOf(value >> (word * Word16.BITS)));
      }
   }

   public final void writeText(final String text) {
      final int length = Conversions.lengthOf(text);
      writeInt(length);
      for (int index = 0; index < length; index++) {
         writeWord(Word16.fromInt(Conversions.codeAt(text, index)));
      }
   }

   public final void writeFIFO(final WordFIFO fifo) {
      writeInt(fifo.count());
      for (int index = 0; index < WordFIFO.CAPACITY; index++) {
         writeWord(fifo.word(index));
      }
   }

   public void dispose() {
   }

}
