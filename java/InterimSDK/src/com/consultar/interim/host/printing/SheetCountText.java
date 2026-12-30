package com.consultar.interim.host.printing;

public class SheetCountText {

   public static String of(int sheets) {
      if (sheets == 0) {
         return "No sheets yet";
      }
      return sheets == 1 ? "1 sheet" : String.valueOf(sheets) + " sheets";
   }

   public void dispose() {
   }

}
