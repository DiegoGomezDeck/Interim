package com.consultar.interim.dover;

public class DoverIdle implements DoverEngineState {

   @Override
   public void printRequest(DoverEngine engine) {
      engine.coldStart();
   }

   @Override
   public void endOfCycle(DoverEngine engine) {
   }

   @Override
   public boolean feedsSheet() {
      return false;
   }

   public void dispose() {
   }

}
