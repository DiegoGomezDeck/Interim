package com.consultar.altoalan.cpu;

import com.consultar.altoalan.words.BitField;

public class MicroInstruction {

   private static final BitField RSEL   = new BitField(27, 5);
   private static final BitField ALUF   = new BitField(23, 4);
   private static final BitField BS     = new BitField(20, 3);
   private static final BitField F1     = new BitField(16, 4);
   private static final BitField F2     = new BitField(12, 4);
   private static final BitField LOAD_T = new BitField(11, 1);
   private static final BitField LOAD_L = new BitField(10, 1);
   private static final BitField NEXT   = new BitField(0, 10);

   private final int _word;

   public MicroInstruction(int word) {
      _word = word;
   }

   public final int rsel() {
      return MicroInstruction.RSEL.extractFrom(_word);
   }

   public final int aluFunction() {
      return MicroInstruction.ALUF.extractFrom(_word);
   }

   public final int busSource() {
      return MicroInstruction.BS.extractFrom(_word);
   }

   public final int f1() {
      return MicroInstruction.F1.extractFrom(_word);
   }

   public final int f2() {
      return MicroInstruction.F2.extractFrom(_word);
   }

   public final boolean loadsT() {
      return MicroInstruction.LOAD_T.isSetIn(_word);
   }

   public final boolean loadsL() {
      return MicroInstruction.LOAD_L.isSetIn(_word);
   }

   public final int next() {
      return MicroInstruction.NEXT.extractFrom(_word);
   }

   public void dispose() {
   }

}
