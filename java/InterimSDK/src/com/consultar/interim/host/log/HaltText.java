package com.consultar.interim.host.log;

public class HaltText {

   public static String of(final String alto, final String reason, long cycles) {
      return alto + " halted at cycle " + String.valueOf(cycles) + ": " + reason;
   }

   public void dispose() {
   }

}
