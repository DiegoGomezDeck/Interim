package com.consultar.interim.snapshot;

import com.consultar.interim.words.Conversions;
import com.consultar.interim.words.Word16;

public class SnapshotWriter {

   private static final int LONG_WORDS   = 4;
   private static final int LENGTH_WORDS = 2;
   private static final int MAX_DEPTH    = 8;

   private final Snapshot _snapshot;
   private int[]          _contents = new int[8];
   private int            _depth;

   private void appendText(final String text) {
      for (int index = 0; index < Conversions.lengthOf(text); index++) {
         appendWord(Word16.fromInt(Conversions.codeAt(text, index)));
      }
   }

   private void open(final String name) {
      if (_depth == SnapshotWriter.MAX_DEPTH) {
         throw new RuntimeException("the snapshot has sections too deep");
      }
      appendWord(Word16.fromInt(Conversions.lengthOf(name)));
      appendText(name);
      appendWord((short) 0);
      appendWord((short) 0);
      _contents[_depth] = _snapshot.size();
      _depth++;
   }

   private void close() {
      _depth--;
      final int content = _contents[_depth];
      final int length  = _snapshot.size() - content;
      _snapshot.replace(content - SnapshotWriter.LENGTH_WORDS, Word16.fromInt(length >> Word16.BITS));
      _snapshot.replace(content - 1, Word16.fromInt(length));
   }

   public SnapshotWriter(Snapshot snapshot) {
      _snapshot = snapshot;
      _depth    = 0;
   }

   public final void openSection(final String name) {
      open(name);
   }

   public final void closeSection() {
      close();
   }

   public final void openBlock(final String name) {
      open(name);
   }

   public final void appendWord(short word) {
      _snapshot.append(word);
   }

   public final void appendBool(boolean flag) {
      appendWord(Word16.fromInt(Word16.bitOf(flag)));
   }

   public final void closeBlock() {
      close();
   }

   public final void writeWord(final String name, short word) {
      writeInt(name, word & 0xFFFF);
   }

   public final void writeBool(final String name, boolean flag) {
      writeLong(name, Word16.bitOf(flag));
   }

   public final void writeInt(final String name, int value) {
      writeLong(name, value);
   }

   public final void writeLong(final String name, long value) {
      openBlock(name);
      for (int word = SnapshotWriter.LONG_WORDS - 1; word >= 0; word--) {
         appendWord(Conversions.lowWordOf(value >> (word * Word16.BITS)));
      }
      closeBlock();
   }

   public final void writeText(final String name, final String text) {
      openBlock(name);
      appendText(text);
      closeBlock();
   }

   public void dispose() {
   }

}
