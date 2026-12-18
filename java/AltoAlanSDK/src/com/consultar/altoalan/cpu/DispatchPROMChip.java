package com.consultar.altoalan.cpu;

public interface DispatchPROMChip {

   void dispose();

   String prom();

   int dispatchOf(int dataLines);

}
