package com.consultar.interim.dover;

public interface PrintingEngine {

   void dispose();

   void externalCommand1(int value);

   boolean printMode();

   boolean scanLine();

   boolean feedsSheet();

   void videoOn(int bitClock);

   void video(int scanLine, int word, short data);

   void videoOff();

   short statusWord(int word);

}
