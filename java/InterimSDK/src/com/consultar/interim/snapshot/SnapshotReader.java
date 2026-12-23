package com.consultar.interim.snapshot;

import com.consultar.interim.words.Conversions;
import com.consultar.interim.words.Word16;

public class SnapshotReader {

   private static final int LONG_WORDS   = 4;
   private static final int LENGTH_WORDS = 2;
   private static final int MAX_DEPTH    = 8;
   private static final int NONE         = -1;

   private final Snapshot _snapshot;
   private int[]          _entries = new int[9];
   private int[]          _starts  = new int[9];
   private int[]          _nexts   = new int[9];
   private int[]          _ends    = new int[9];
   private int            _depth;

   private boolean isNamed(int entry, final String name) {
      final int length = Conversions.lengthOf(name);
      if ((_snapshot.word(entry) & 0xFFFF) != length) {
         return false;
      }
      for (int index = 0; index < length; index++) {
         if ((_snapshot.word(entry + 1 + index) & 0xFFFF) != Conversions.codeAt(name, index)) {
            return false;
         }
      }
      return true;
   }

   private int lengthOf(int entry) {
      final int content = contentOf(entry);
      return Word16.toSigned(_snapshot.word(content - SnapshotReader.LENGTH_WORDS)) * Word16.MODULUS + (_snapshot.word(content - 1) & 0xFFFF);
   }

   private int contentOf(int entry) {
      return entry + 1 + (_snapshot.word(entry) & 0xFFFF) + SnapshotReader.LENGTH_WORDS;
   }

   private int endOf(int entry) {
      final int content = contentOf(entry);
      final int length  = lengthOf(entry);
      if (length < 0 || length > _ends[_depth] - content) {
         throw new RuntimeException("the snapshot is damaged at word " + String.valueOf(entry));
      }
      return content + length;
   }

   private int entryNamed(final String name) {
      final int next  = _nexts[_depth];
      final int ahead = entryNamed(name, next, _ends[_depth]);
      return ahead == SnapshotReader.NONE ? entryNamed(name, _starts[_depth], next) : ahead;
   }

   private int entryNamed(final String name, int first, int end) {
      for (int entry = first; entry < end; entry = endOf(entry)) {
         if (isNamed(entry, name)) {
            return entry;
         }
      }
      return SnapshotReader.NONE;
   }

   private String nameOf(int entry) {
      String name = "";
      for (int index = 0; index < (_snapshot.word(entry) & 0xFFFF); index++) {
         name += Conversions.characterOf(_snapshot.word(entry + 1 + index) & 0xFFFF);
      }
      return name;
   }

   private String path() {
      String names = nameOf(_entries[1]);
      for (int depth = 2; depth <= _depth; depth++) {
         names = names + "/" + nameOf(_entries[depth]);
      }
      return names;
   }

   private void open(final String name) {
      if (_depth == SnapshotReader.MAX_DEPTH) {
         throw new RuntimeException("the snapshot has sections too deep");
      }
      final int entry   = entryNamed(name);
      final int content = entry == SnapshotReader.NONE ? _nexts[_depth] : contentOf(entry);
      final int end     = entry == SnapshotReader.NONE ? _nexts[_depth] : endOf(entry);
      _nexts[_depth] = end;
      _depth++;
      _entries[_depth] = entry;
      _starts[_depth]  = content;
      _nexts[_depth]   = content;
      _ends[_depth]    = end;
   }

   private boolean isAtEnd() {
      return _nexts[_depth] == _ends[_depth];
   }

   private long nextLong() {
      long value = Word16.toSigned(nextWord((short) 0));
      for (int word = 1; word < SnapshotReader.LONG_WORDS; word++) {
         value = value * Word16.MODULUS + (nextWord((short) 0) & 0xFFFF);
      }
      return value;
   }

   private void close() {
      _depth--;
   }

   public SnapshotReader(Snapshot snapshot) {
      _snapshot   = snapshot;
      _depth      = 0;
      _entries[0] = SnapshotReader.NONE;
      _starts[0]  = 0;
      _nexts[0]   = 0;
      _ends[0]    = snapshot.size();
   }

   public final boolean has(final String name) {
      return entryNamed(name) != SnapshotReader.NONE;
   }

   public final void openSection(final String name) {
      open(name);
   }

   public final void closeSection() {
      close();
   }

   public final void openBlock(final String name, int words) {
      open(name);
      final int saved = _ends[_depth] - _starts[_depth];
      if (_entries[_depth] != SnapshotReader.NONE && saved != words) {
         throw new RuntimeException("the snapshot has " + String.valueOf(saved) + " words of " + path() + ", not " + String.valueOf(words));
      }
   }

   public final short nextWord(short current) {
      if (isAtEnd()) {
         return current;
      }
      final short word = _snapshot.word(_nexts[_depth]);
      _nexts[_depth]++;
      return word;
   }

   public final boolean nextBool(boolean current) {
      return (nextWord(Word16.fromInt(Word16.bitOf(current))) & 0xFFFF) != 0;
   }

   public final void closeBlock() {
      close();
   }

   public final short readWord(final String name, short current) {
      return Word16.fromInt(readInt(name, current & 0xFFFF));
   }

   public final boolean readBool(final String name, boolean current) {
      return readLong(name, Word16.bitOf(current)) != 0;
   }

   public final int readInt(final String name, int current) {
      return Conversions.lowIntOf(readLong(name, current));
   }

   public final long readLong(final String name, long current) {
      openBlock(name, SnapshotReader.LONG_WORDS);
      final long value = isAtEnd() ? current : nextLong();
      closeBlock();
      return value;
   }

   public final String readText(final String name, final String current) {
      if (!has(name)) {
         return current;
      }
      String text = "";
      open(name);
      while (!isAtEnd()) {
         text += Conversions.characterOf(nextWord((short) 0) & 0xFFFF);
      }
      close();
      return text;
   }

   public void dispose() {
   }

}
