package com.consultar.interim.trident;

import com.consultar.interim.words.WordFIFO;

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

   public void dispose() {
   }

}
