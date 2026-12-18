package com.consultar.altoalan.timing;

public class NoCycleClock implements CycleClock {

   @Override
   public long cycles() {
      return 0;
   }

   public void dispose() {
   }

}
