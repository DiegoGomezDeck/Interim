package com.consultar.interim.host.room;

import com.consultar.interim.ethernet.EthernetStation;

public interface CycledMachine extends EthernetStation {

   void startFrame(double startMillis);

   void endFrame();

   void dispose();

}
