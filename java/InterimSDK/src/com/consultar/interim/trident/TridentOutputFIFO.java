package com.consultar.interim.trident;

import com.consultar.interim.memory.WordFIFO;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class TridentOutputFIFO {

   private static final short TAG  = (short) 1;
   private static final short DATA = (short) 0;

   private WordFIFO _words;
   private WordFIFO _tagBits;

   private void load(short word, short tagBit) {
      if (_words.isFull()) {
         return;
      }
      _words.load(word);
      _tagBits.load(tagBit);
   }

   public TridentOutputFIFO() {
      _words   = new WordFIFO();
      _tagBits = new WordFIFO();
   }

   public final boolean isEmpty() {
      return _words.isEmpty();
   }

   public final int count() {
      return _words.count();
   }

   public final boolean isTag() {
      return (_tagBits.first() & 0xFFFF) == (TridentOutputFIFO.TAG & 0xFFFF);
   }

   public final void loadTag(short word) {
      load(word, TridentOutputFIFO.TAG);
   }

   public final void loadData(short word) {
      load(word, TridentOutputFIFO.DATA);
   }

   public final short take() {
      _tagBits.take();
      return _words.take();
   }

   public final void clear() {
      _words.clear();
      _tagBits.clear();
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openSection("words");
      _words.saveTo(writer);
      writer.closeSection();
      writer.openSection("tagBits");
      _tagBits.saveTo(writer);
      writer.closeSection();
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openSection("words");
      _words.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("tagBits");
      _tagBits.restoreFrom(reader);
      reader.closeSection();
   }

   public void dispose() {
   }

}
