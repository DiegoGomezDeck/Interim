package com.consultar.interim.memory;

public class MemoryMap {

   public static final int FIRST_IO_ADDRESS = 0177000;

   public static boolean isIOAddress(int address) {
      return address >= MemoryMap.FIRST_IO_ADDRESS;
   }

   public void dispose() {
   }

}
