package com.consultar.interim.host.panels;

public class AloneText {

   public static String offeredWhen(boolean isAlone) {
      return isAlone ? GlobalMembersAloneText.SHOW_THE_ROOM : GlobalMembersAloneText.SHOW_ALONE;
   }

   public static String tileWhen(boolean isAlone) {
      return isAlone ? GlobalMembersAloneText.ROOM : GlobalMembersAloneText.ALONE;
   }

   public void dispose() {
   }

}
