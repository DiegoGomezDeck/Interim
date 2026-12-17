package com.consultar.altoalan.memory;

import com.consultar.altoalan.cpu.Task;
import com.consultar.altoalan.words.Word16;

public class MainMemory {

   private static final int   FIRST_IO_ADDRESS   = 0177000;
   private static final int   TRUE_MEMORY_WORDS  = MainMemory.FIRST_IO_ADDRESS;
   private static final int   BANKS              = 4;
   private static final int   BANK_WORDS         = 0200000;
   private static final int   TASKS              = 16;
   private static final int   FIRST_BANK_ADDRESS = 0177740;
   private static final short BANK_FILL          = (short) 0177760;
   private static final int   NORMAL_BANK_SHIFT  = 2;
   private static final int   BANK_MASK          = 3;

   private final IOArea _ioArea;
   private short[]      _words         = new short[262144];
   private short[]      _bankRegisters = new short[16];

   private static boolean isIOArea(int address) {
      return address >= MainMemory.FIRST_IO_ADDRESS;
   }

   private static boolean isBankRegister(int address) {
      return address >= MainMemory.FIRST_BANK_ADDRESS && address < MainMemory.FIRST_BANK_ADDRESS + MainMemory.TASKS;
   }

   private int bank(Task task, boolean extended) {
      final int bankRegister = _bankRegisters[task.getValue()] & 0xFFFF;
      return extended ? bankRegister & MainMemory.BANK_MASK : (bankRegister >> MainMemory.NORMAL_BANK_SHIFT) & MainMemory.BANK_MASK;
   }

   public MainMemory(IOArea ioArea) {
      _ioArea = ioArea;
      for (int address = 0; address < MainMemory.BANKS * MainMemory.BANK_WORDS; address++) {
         _words[address] = (short) 0;
      }
      for (int task = 0; task < MainMemory.TASKS; task++) {
         _bankRegisters[task] = (short) 0;
      }
   }

   public final short read(int address) {
      return read(address, Task.EMULATOR, false);
   }

   public final void write(int address, short word) {
      write(address, word, Task.EMULATOR, false);
   }

   public final short read(int address, Task task, boolean extended) {
      if (MainMemory.isBankRegister(address)) {
         return Word16.fromInt(MainMemory.BANK_FILL & 0xFFFF | _bankRegisters[address - MainMemory.FIRST_BANK_ADDRESS] & 0xFFFF);
      }
      if (MainMemory.isIOArea(address)) {
         return _ioArea.read(address);
      }
      return _words[bank(task, extended) * MainMemory.BANK_WORDS + address];
   }

   public final void write(int address, short word, Task task, boolean extended) {
      if (MainMemory.isBankRegister(address)) {
         _bankRegisters[address - MainMemory.FIRST_BANK_ADDRESS] = word;
      }
      else if (MainMemory.isIOArea(address)) {
         _ioArea.write(address, word);
      }
      else {
         _words[bank(task, extended) * MainMemory.BANK_WORDS + address] = word;
      }
   }

   public void dispose() {
   }

}
