package com.consultar.interim.memory;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.words.Word16;

public class XMMainMemory implements MainMemory {

   private static final int   FIRST_IO_ADDRESS   = 0177000;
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
      return address >= XMMainMemory.FIRST_IO_ADDRESS;
   }

   private static boolean isBankRegister(int address) {
      return address >= XMMainMemory.FIRST_BANK_ADDRESS && address < XMMainMemory.FIRST_BANK_ADDRESS + XMMainMemory.TASKS;
   }

   private int bank(Task task, boolean extended) {
      final int bankRegister = _bankRegisters[task.getValue()] & 0xFFFF;
      return extended ? bankRegister & XMMainMemory.BANK_MASK : (bankRegister >> XMMainMemory.NORMAL_BANK_SHIFT) & XMMainMemory.BANK_MASK;
   }

   private void clearBankRegisters() {
      for (int task = 0; task < XMMainMemory.TASKS; task++) {
         _bankRegisters[task] = (short) 0;
      }
   }

   public XMMainMemory(IOArea ioArea) {
      _ioArea = ioArea;
      for (int address = 0; address < XMMainMemory.BANKS * XMMainMemory.BANK_WORDS; address++) {
         _words[address] = (short) 0;
      }
      clearBankRegisters();
   }

   public final short read(int address) {
      return read(address, Task.EMULATOR, false);
   }

   public final void write(int address, short word) {
      write(address, word, Task.EMULATOR, false);
   }

   @Override
   public short read(int address, Task task, boolean extended) {
      if (XMMainMemory.isBankRegister(address)) {
         return Word16.fromInt(XMMainMemory.BANK_FILL & 0xFFFF | _bankRegisters[address - XMMainMemory.FIRST_BANK_ADDRESS] & 0xFFFF);
      }
      if (XMMainMemory.isIOArea(address)) {
         return _ioArea.read(address);
      }
      return _words[bank(task, extended) * XMMainMemory.BANK_WORDS + address];
   }

   @Override
   public void write(int address, short word, Task task, boolean extended) {
      if (XMMainMemory.isBankRegister(address)) {
         _bankRegisters[address - XMMainMemory.FIRST_BANK_ADDRESS] = word;
      }
      else if (XMMainMemory.isIOArea(address)) {
         _ioArea.write(address, word);
      }
      else {
         _words[bank(task, extended) * XMMainMemory.BANK_WORDS + address] = word;
      }
   }

   @Override
   public void resetBankRegisters() {
      clearBankRegisters();
   }

   public void dispose() {
   }

}
