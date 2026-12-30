package com.consultar.interim.host.room;

public interface SteppedMachine {

   void dispose();

   void step();

   boolean isHalted();

}
