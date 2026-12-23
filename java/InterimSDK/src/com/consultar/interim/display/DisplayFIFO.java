package com.consultar.interim.display;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public class DisplayFIFO {

   private static final int RAM_WORDS      = 16;
   private static final int STOPWAKE_WORDS = 12;

   private short[] _ram = new short[16];
   private int     _ra;
   private int     _wa;

   private int count() {
      return (_wa - _ra + DisplayFIFO.RAM_WORDS) % DisplayFIFO.RAM_WORDS;
   }

   public DisplayFIFO() {
      _ra = 0;
      _wa = 0;
      for (int address = 0; address < DisplayFIFO.RAM_WORDS; address++) {
         _ram[address] = (short) 0;
      }
   }

   public final boolean isEmpty() {
      return count() == 0;
   }

   public final boolean stopwake() {
      return count() >= DisplayFIFO.STOPWAKE_WORDS;
   }

   public final void load(short word) {
      _ram[_wa] = word;
      _wa       = (_wa + 1) % DisplayFIFO.RAM_WORDS;
   }

   public final short take() {
      final short word = _ram[_ra];
      _ra = (_ra + 1) % DisplayFIFO.RAM_WORDS;
      return word;
   }

   public final void clear() {
      _ra = 0;
      _wa = 0;
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openBlock("RAM");
      for (int address = 0; address < DisplayFIFO.RAM_WORDS; address++) {
         writer.appendWord(_ram[address]);
      }
      writer.closeBlock();
      writer.writeInt("RA", _ra);
      writer.writeInt("WA", _wa);
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openBlock("RAM", DisplayFIFO.RAM_WORDS);
      for (int address = 0; address < DisplayFIFO.RAM_WORDS; address++) {
         _ram[address] = reader.nextWord(_ram[address]);
      }
      reader.closeBlock();
      _ra = reader.readInt("RA", _ra);
      _wa = reader.readInt("WA", _wa);
   }

   public void dispose() {
   }

}
