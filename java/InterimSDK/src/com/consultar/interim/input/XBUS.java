package com.consultar.interim.input;

public class XBUS {

   private static final int   ADDRESS = 0177020;
   private static final int   WORDS   = 4;
   private static final short OPEN    = (short) 0177777;

   public XBUS() {
   }

   public static boolean isXBUS(int address) {
      return address >= XBUS.ADDRESS && address < XBUS.ADDRESS + XBUS.WORDS;
   }

   public final short read() {
      return XBUS.OPEN;
   }

   public void dispose() {
   }

}
