package com.consultar.interim.host.hytype;

import com.consultar.interim.dover.PageSink;
import com.consultar.interim.host.hardwaresound.HardwareNoise;
import com.consultar.interim.host.hardwaresound.HardwareNoiseSink;
import com.consultar.interim.host.hardwaresound.NoHardwareNoiseSink;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.utilityport.UtilityPortDevice;

public class HyTypePrinter implements UtilityPortDevice {

   private static final short READY_WITHOUT_CHECK = (short) 0061777;
   private static final int   PAPER_STROBE        = 0100000;
   private static final int   RESTORE             = 0040000;
   private static final int   RIBBON_UP           = 0020000;
   private static final int   DAISY_STROBE        = 0010000;
   private static final int   CARRIAGE_STROBE     = 0004000;
   private static final int   NEGATIVE            = 0002000;
   private static final int   MAGNITUDE           = 0001777;
   private static final int   CHARACTER           = 0000177;
   private static final int   BLACKEST            = 8;

   private HyTypePaper         _paper;
   private short               _utilout;
   private int                 _carriage;
   private int                 _strikes;
   private HyTypeWork          _work;
   private NoHardwareNoiseSink _silence;
   private HardwareNoiseSink   _noises;

   private static int displacementIn(short word) {
      final int magnitude = word & 0xFFFF & HyTypePrinter.MAGNITUDE;
      return (word & 0xFFFF & HyTypePrinter.NEGATIVE) != 0 ? -magnitude : magnitude;
   }

   private boolean isStrobed(short word, int strobe) {
      return (word & 0xFFFF & strobe) != 0 && (_utilout & 0xFFFF & strobe) == 0;
   }

   private void rest() {
      _work.carriageAt(HyTypePaper.partAcross(_carriage));
      _work.paperAt(_paper.partFed());
      _work.startFrame();
   }

   private void restore() {
      _carriage = 0;
      _strikes  = 0;
      _work.carriageAt(HyTypePaper.partAcross(_carriage));
   }

   private void moveCarriage(int displacement) {
      _carriage += displacement;
      _strikes   = 0;
      _work.carriageAt(HyTypePaper.partAcross(_carriage));
   }

   private void feedPaper(int displacement) {
      if (_paper.isOutAfter(displacement)) {
         _work.takeNewSheet();
      }
      _paper.feed(displacement);
      _strikes = 0;
      _work.paperAt(_paper.partFed());
   }

   private void print(int character) {
      _paper.strike(character, _carriage, Math.min(_strikes, HyTypePrinter.BLACKEST));
      _strikes++;
      _work.struck();
   }

   public HyTypePrinter() {
      _paper    = new HyTypePaper();
      _utilout  = (short) 0;
      _carriage = 0;
      _strikes  = 0;
      _work     = new HyTypeWork();
      _silence  = new NoHardwareNoiseSink();
      _noises   = _silence;
      rest();
   }

   // public HyTypePrinter(final HyTypePrinter unused1) { /* no implementation */ }

   // public final HyTypePrinter operator=(final HyTypePrinter unused1) { /* no implementation */ }

   public final void connect(PageSink pageSink) {
      _paper.connect(pageSink);
   }

   public final void connectNoises(HardwareNoiseSink noises) {
      _noises = noises;
   }

   @Override
   public void outputLatched(long cycle, short word) {
      if (isStrobed(word, HyTypePrinter.RESTORE)) {
         restore();
      }
      if (isStrobed(word, HyTypePrinter.CARRIAGE_STROBE)) {
         moveCarriage(HyTypePrinter.displacementIn(word));
      }
      if (isStrobed(word, HyTypePrinter.PAPER_STROBE)) {
         feedPaper(HyTypePrinter.displacementIn(word));
      }
      if (isStrobed(word, HyTypePrinter.DAISY_STROBE) && (word & 0xFFFF & HyTypePrinter.RIBBON_UP) != 0) {
         print(word & 0xFFFF & HyTypePrinter.CHARACTER);
         _noises.writeNoise(cycle, HardwareNoise.STRIKE, 1);
      }
      _utilout = word;
   }

   @Override
   public short inputLines() {
      return HyTypePrinter.READY_WITHOUT_CHECK;
   }

   public final HyTypeWork work() {
      return _work;
   }

   public final void startFrame() {
      _work.startFrame();
   }

   public final void saveTo(SnapshotWriter writer) {
      _paper.saveTo(writer);
      writer.writeWord("UTILOUT", _utilout);
      writer.writeInt("carriage", _carriage);
      writer.writeInt("strikes", _strikes);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _paper.restoreFrom(reader);
      _utilout  = reader.readWord("UTILOUT", _utilout);
      _carriage = reader.readInt("carriage", _carriage);
      _strikes  = reader.readInt("strikes", _strikes);
      rest();
   }

   public void dispose() {
   }

}
