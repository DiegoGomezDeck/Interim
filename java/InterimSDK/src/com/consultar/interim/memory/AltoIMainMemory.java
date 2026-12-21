package com.consultar.interim.memory;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class AltoIMainMemory implements MainMemory {

   private static final int FIRST_IO_ADDRESS = 0177000;

   private final IOArea _ioArea;
   private short[]      _words = new short[65024];

   private static boolean isIOArea(int address) {
      return address >= AltoIMainMemory.FIRST_IO_ADDRESS;
   }

   public AltoIMainMemory(IOArea ioArea) {
      _ioArea = ioArea;
      for (int address = 0; address < AltoIMainMemory.FIRST_IO_ADDRESS; address++) {
         _words[address] = (short) 0;
      }
   }

   public final short read(int address) {
      if (AltoIMainMemory.isIOArea(address)) {
         return _ioArea.read(address);
      }
      return _words[address];
   }

   public final void write(int address, short word) {
      if (AltoIMainMemory.isIOArea(address)) {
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
      for (int address = 0; address < AltoIMainMemory.FIRST_IO_ADDRESS; address++) {
         writer.writeWord(_words[address]);
      }
   }

   @Override
   public void restoreFrom(SnapshotReader reader) {
      for (int address = 0; address < AltoIMainMemory.FIRST_IO_ADDRESS; address++) {
         _words[address] = reader.readWord();
      }
   }

   public void dispose() {
   }

}
