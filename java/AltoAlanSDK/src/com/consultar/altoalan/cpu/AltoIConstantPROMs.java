package com.consultar.altoalan.cpu;

import com.consultar.altoalan.words.Octal;

public class AltoIConstantPROMs implements ConstantPROMs {

   @Override
   public String prom(int index) {
      return "C" + Octal.text(index) + "_23.BIN";
   }

   @Override
   public int bits(int dataLines) {
      return dataLines;
   }

   public void dispose() {
   }

}
