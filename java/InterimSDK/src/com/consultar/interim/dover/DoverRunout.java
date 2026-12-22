package com.consultar.interim.dover;

public class DoverRunout implements DoverEngineState {

   @Override
   public void printRequest(DoverEngine engine) {
      engine.requestSheet();
   }

   @Override
   public void endOfCycle(DoverEngine engine) {
      if (engine.sheetRequested()) {
         engine.innerLoop();
      }
      else {
         engine.gratuitousCycle();
      }
   }

   @Override
   public boolean feedsSheet() {
      return false;
   }

   public void dispose() {
   }

}
