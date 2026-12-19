package com.consultar.interim.cpu;

import com.consultar.interim.words.Octal;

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
