package com.consultar.interim.dover;

public interface DoverEngineState {

   void dispose();

   void printRequest(DoverEngine engine);

   void endOfCycle(DoverEngine engine);

   boolean feedsSheet();

}
