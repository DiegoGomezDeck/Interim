package com.consultar.interim.memory;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class AltoIMainMemory implements MainMemory {

   private final IOArea _ioArea;
   private short[]      _words = new short[65024];

   public AltoIMainMemory(IOArea ioArea) {
      _ioArea = ioArea;
      for (int address = 0; address < MemoryMap.FIRST_IO_ADDRESS; address++) {
         _words[address] = (short) 0;
      }
   }

   public final short read(int address) {
      if (MemoryMap.isIOAddress(address)) {
         return _ioArea.read(address);
      }
      return _words[address];
   }

   public final void write(int address, short word) {
      if (MemoryMap.isIOAddress(address)) {
         _ioArea.write(address, word);
      }
      else {
         _words[address] = word;
      }
   }

   @Override
   public short read(int address, Task task, boolean extended) {
      return read(address);
   }

   @Override
   public void write(int address, short word, Task task, boolean extended) {
      write(address, word);
   }

   @Override
   public void bootstrap() {
   }

   @Override
   public void reference(int address, Task task, boolean extended, boolean refresh) {
   }

   @Override
   public void clockWAKEPART() {
   }

   @Override
   public void connectPARTWakeup(PARTWakeup wakeup) {
   }

   @Override
   public void saveTo(SnapshotWriter writer) {
      writer.openBlock("words");
      for (int address = 0; address < MemoryMap.FIRST_IO_ADDRESS; address++) {
         writer.appendWord(_words[address]);
      }
      writer.closeBlock();
   }

   @Override
   public void restoreFrom(SnapshotReader reader) {
      reader.openBlock("words", MemoryMap.FIRST_IO_ADDRESS);
      for (int address = 0; address < MemoryMap.FIRST_IO_ADDRESS; address++) {
         _words[address] = reader.nextWord(_words[address]);
      }
      reader.closeBlock();
   }

   public void dispose() {
   }

}
