package com.consultar.interim.host.panels;

public class BackToLobby {

   public static String question() {
      return GlobalMembersBackToLobby.QUESTION;
   }

   public static String warning(int altos) {
      return altos == 1 ? GlobalMembersBackToLobby.ONE_SWITCHED_OFF : GlobalMembersBackToLobby.SEVERAL_SWITCHED_OFF;
   }

   public static String confirmation() {
      return GlobalMembersBackToLobby.CONFIRMATION;
   }

   public void dispose() {
   }

}
