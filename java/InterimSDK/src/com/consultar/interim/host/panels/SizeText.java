package com.consultar.interim.host.panels;

public class SizeText {

   public static String larger() {
      return GlobalMembersSizeText.LARGER;
   }

   public static String smaller() {
      return GlobalMembersSizeText.SMALLER;
   }

   public static String largerWhen(boolean isTheLargest) {
      return isTheLargest ? GlobalMembersSizeText.SHOW_ALONE : GlobalMembersSizeText.MAKE_IT_LARGER;
   }

   public static String smallerWhen(boolean isAlone) {
      return isAlone ? GlobalMembersSizeText.SHOW_THE_ROOM : GlobalMembersSizeText.SHOW_EVERY_ONE;
   }

   public void dispose() {
   }

}
