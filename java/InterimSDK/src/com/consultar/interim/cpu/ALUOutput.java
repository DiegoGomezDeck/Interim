package com.consultar.interim.cpu;

public class ALUOutput {

   private short   _word;
   private boolean _carry;

   public ALUOutput() {
      _word  = (short) 0;
      _carry = false;
   }

   public final void hold(short word, boolean carry) {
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
