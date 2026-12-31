package com.consultar.interim.host.printing;

public class SheetCountText {

   public static String of(int sheets) {
      if (sheets == 0) {
         return "No sheets yet";
      }
      return sheets == 1 ? "1 sheet" : String.valueOf(sheets) + " sheets";
   }

   public static String seeThem(int sheets) {
      return "See the " + (sheets == 1 ? "sheet" : SheetCountText.of(sheets));
   }

   public void dispose() {
   }

}
