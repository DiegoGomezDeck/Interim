package com.consultar.interim.host.panels;

public class PowerOffQuestion {

   public static String question(final String alto) {
      return GlobalMembersPowerOffQuestion.POWER_OFF + GlobalMembersPowerOffQuestion.SPACE + alto + GlobalMembersPowerOffQuestion.QUESTION_MARK;
   }

   public static String warning() {
      return GlobalMembersPowerOffQuestion.WARNING;
   }

   public static String confirmation() {
      return GlobalMembersPowerOffQuestion.POWER_OFF;
   }

   public void dispose() {
   }

}
