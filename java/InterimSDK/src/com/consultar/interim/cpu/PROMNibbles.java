package com.consultar.interim.cpu;

public class PROMNibbles {

   public static void require(PROMImages proms, final String prom, int nibbles, final String kind) {
      if (proms.size(prom) != nibbles) {
         throw new RuntimeException("a " + kind + " PROM holds " + String.valueOf(nibbles) + " nibbles");
      }
   }

   public void dispose() {
   }

}
