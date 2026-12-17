package com.consultar.altoalan.memory;

public class MainMemory {

   private static final int FIRST_IO_ADDRESS  = 0177000;
   private static final int TRUE_MEMORY_WORDS = MainMemory.FIRST_IO_ADDRESS;

   private final IOArea _ioArea;
   private short[]      _words = new short[65024];

   private static boolean isIOArea(int address) {
      return address >= MainMemory.FIRST_IO_ADDRESS;
   }

   public MainMemory(IOArea ioArea) {
      _ioArea = ioArea;
      for (int address = 0; address < MainMemory.TRUE_MEMORY_WORDS; address++) {
         _words[address] = (short) 0;
      }
   }

   public final short read(int address) {
      if (MainMemory.isIOArea(address)) {
         return _ioArea.read(address);
      }
      return _words[address];
   }

   public final void write(int address, short word) {
      if (MainMemory.isIOArea(address)) {
         _ioArea.write(address, word);
      }
      else {
         _words[address] = word;
      }
   }

   public void dispose() {
   }

}
