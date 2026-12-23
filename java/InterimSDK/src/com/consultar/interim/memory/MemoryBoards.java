package com.consultar.interim.memory;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class MemoryBoards {

   private static final int WORDS             = 01000000;
   private static final int DOUBLE_WORD_SHIFT = 1;
   private static final int ODD_WORD          = 1;

   private short[] _words     = new short[262144];
   private short[] _checkBits = new short[131072];

   public MemoryBoards() {
      for (int address = 0; address < MemoryBoards.WORDS; address++) {
         _words[address] = (short) 0;
      }
      for (int doubleWord = 0; doubleWord < MemoryBoards.WORDS >> MemoryBoards.DOUBLE_WORD_SHIFT; doubleWord++) {
         _checkBits[doubleWord] = HammingCode.checkBits(0);
      }
   }

   public final short read(int address) {
      return _words[address];
   }

   public final void write(int address, short word) {
      _words[address] = word;
   }

   public final int readDoubleWord(int address) {
      final int evenWord = read(address & ~MemoryBoards.ODD_WORD) & 0xFFFF;
      final int oddWord  = read(address | MemoryBoards.ODD_WORD) & 0xFFFF;
      return evenWord << Word16.BITS | oddWord;
   }

   public final void writeDoubleWord(int address, int doubleWord, short checkBits) {
      write(address & ~MemoryBoards.ODD_WORD, Word16.fromUnsignedInt(doubleWord >>> Word16.BITS));
      write(address | MemoryBoards.ODD_WORD, Word16.fromUnsignedInt(doubleWord));
      writeCheckBits(address, checkBits);
   }

   public final short readCheckBits(int address) {
      return _checkBits[address >> MemoryBoards.DOUBLE_WORD_SHIFT];
   }

   public final void writeCheckBits(int address, short checkBits) {
      _checkBits[address >> MemoryBoards.DOUBLE_WORD_SHIFT] = checkBits;
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openBlock("words");
      for (int address = 0; address < MemoryBoards.WORDS; address++) {
         writer.appendWord(_words[address]);
      }
      writer.closeBlock();
      writer.openBlock("checkBits");
      for (int doubleWord = 0; doubleWord < MemoryBoards.WORDS >> MemoryBoards.DOUBLE_WORD_SHIFT; doubleWord++) {
         writer.appendWord(_checkBits[doubleWord]);
      }
      writer.closeBlock();
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openBlock("words", MemoryBoards.WORDS);
      for (int address = 0; address < MemoryBoards.WORDS; address++) {
         _words[address] = reader.nextWord(_words[address]);
      }
      reader.closeBlock();
      reader.openBlock("checkBits", MemoryBoards.WORDS >> MemoryBoards.DOUBLE_WORD_SHIFT);
      for (int doubleWord = 0; doubleWord < MemoryBoards.WORDS >> MemoryBoards.DOUBLE_WORD_SHIFT; doubleWord++) {
         _checkBits[doubleWord] = reader.nextWord(_checkBits[doubleWord]);
      }
      reader.closeBlock();
   }

   public void dispose() {
   }

}
