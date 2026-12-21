package com.consultar.interim.display;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class DisplayFIFO {

   private static final int RAM_WORDS  = 16;
   private static final int FULL_WORDS = 12;

   private short[] _ram = new short[16];
   private int     _readAddress;
   private int     _writeAddress;

   private int count() {
      return (_writeAddress - _readAddress + DisplayFIFO.RAM_WORDS) % DisplayFIFO.RAM_WORDS;
   }

   public DisplayFIFO() {
      _readAddress  = 0;
      _writeAddress = 0;
      for (int address = 0; address < DisplayFIFO.RAM_WORDS; address++) {
         _ram[address] = (short) 0;
      }
   }

   public final boolean isEmpty() {
      return count() == 0;
   }

   public final boolean isFull() {
      return count() >= DisplayFIFO.FULL_WORDS;
   }

   public final void load(short word) {
      _ram[_writeAddress] = word;
      _writeAddress       = (_writeAddress + 1) % DisplayFIFO.RAM_WORDS;
   }

   public final short take() {
      final short word = _ram[_readAddress];
      _readAddress = (_readAddress + 1) % DisplayFIFO.RAM_WORDS;
      return word;
   }

   public final void clear() {
      _readAddress  = 0;
      _writeAddress = 0;
   }

   public final void saveTo(SnapshotWriter writer) {
      for (int address = 0; address < DisplayFIFO.RAM_WORDS; address++) {
         writer.writeWord(_ram[address]);
      }
      writer.writeInt(_readAddress);
      writer.writeInt(_writeAddress);
   }

   public final void restoreFrom(SnapshotReader reader) {
      for (int address = 0; address < DisplayFIFO.RAM_WORDS; address++) {
         _ram[address] = reader.readWord();
      }
      _readAddress  = reader.readInt();
      _writeAddress = reader.readInt();
   }

   public void dispose() {
   }

}
