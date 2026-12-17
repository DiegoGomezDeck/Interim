package com.consultar.altoalan.cpu;

public class ALUOutput {

   private final short   _word;
   private final boolean _carry;

   public ALUOutput(short word, boolean carry) {
      _word  = word;
      _carry = carry;
   }

   public final short word() {
      return _word;
   }

   public final boolean carry() {
      return _carry;
   }

   public void dispose() {
   }

}
