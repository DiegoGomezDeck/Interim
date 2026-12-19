package com.consultar.interim.cpu;

public interface DispatchPROMChip {

   void dispose();

   String prom();

   int dispatchOf(int dataLines);

}
