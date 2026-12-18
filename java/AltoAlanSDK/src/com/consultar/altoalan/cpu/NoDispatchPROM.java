package com.consultar.altoalan.cpu;

public class NoDispatchPROM implements DispatchMemory {

   @Override
   public int read(int address) {
      throw new RuntimeException("no dispatch PROM: ACSOURCE and IDISP need ACSOURCE.NEW or ACSOURCE.OLD");
   }

   public void dispose() {
   }

}
