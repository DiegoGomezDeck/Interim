package com.consultar.altoalan.cpu;

import com.consultar.altoalan.words.Octal;

public class AltoIIConstantPROMs implements ConstantPROMs {

   private static final int NIBBLE = 0xF;

   @Override
   public String prom(int index) {
      return "C" + Octal.text(index);
   }

   @Override
   public int bits(int dataLines) {
      return ~dataLines & AltoIIConstantPROMs.NIBBLE;
   }

   public void dispose() {
   }

}
