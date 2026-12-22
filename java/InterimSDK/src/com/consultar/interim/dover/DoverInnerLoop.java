package com.consultar.interim.dover;

public class DoverInnerLoop implements DoverEngineState {

   @Override
   public void printRequest(DoverEngine engine) {
      engine.requestSheet();
   }

   @Override
   public void endOfCycle(DoverEngine engine) {
      if (!engine.sheetRequested()) {
         engine.runout();
      }
   }

   @Override
   public boolean feedsSheet() {
      return true;
   }

   public void dispose() {
   }

}
