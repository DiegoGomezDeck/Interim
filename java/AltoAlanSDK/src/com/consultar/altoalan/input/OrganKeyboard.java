package com.consultar.altoalan.input;

public class OrganKeyboard {

   private static final int   ADDRESS = 0177140;
   private static final int   WORDS   = 16;
   private static final short IDLE    = (short) 0176000;

   public OrganKeyboard() {
   }

   public static boolean isOrganKeyboard(int address) {
      return address >= OrganKeyboard.ADDRESS && address < OrganKeyboard.ADDRESS + OrganKeyboard.WORDS;
   }

   public final short read() {
      return OrganKeyboard.IDLE;
   }

   public void dispose() {
   }

}
