package com.consultar.interim.host.hytype;

import com.consultar.interim.dover.PageSink;
import com.consultar.interim.host.hardwaresound.HardwareNoise;
import com.consultar.interim.host.hardwaresound.HardwareNoiseSink;
import com.consultar.interim.host.hardwaresound.NoHardwareNoiseSink;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.utilityport.UtilityPortDevice;
import com.consultar.interim.words.Word16;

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
   private HyTypeTiming        _timing;
   private boolean             _hasStrikeToSound;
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
      _hasStrikeToSound = false;
      _work.carriageAt(HyTypePaper.partAcross(_carriage));
      _work.paperAt(_paper.partFed());
      _work.startFrame();
   }

   private void restore(long cycle) {
      _timing.restore(cycle);
      _carriage = 0;
      _strikes  = 0;
      _work.carriageAt(HyTypePaper.partAcross(_carriage));
   }

   private void moveCarriage(long cycle, int displacement) {
      _timing.moveCarriage(cycle, displacement);
      _carriage += displacement;
      _strikes   = 0;
      _work.carriageAt(HyTypePaper.partAcross(_carriage));
   }

   private void feedPaper(long cycle, int displacement) {
      _timing.feedPaper(cycle, displacement);
      if (_paper.isOutAfter(displacement)) {
         _work.takeNewSheet();
      }
      _paper.feed(displacement);
      _strikes = 0;
      _work.paperAt(_paper.partFed());
   }

   private void strike(long cycle, short word) {
      final int character = word & 0xFFFF & HyTypePrinter.CHARACTER;
      soundStrike();
      _timing.strike(cycle, character);
      if ((word & 0xFFFF & HyTypePrinter.RIBBON_UP) != 0) {
         print(character);
         _hasStrikeToSound = true;
      }
   }

   private void print(int character) {
      _paper.strike(character, _carriage, Math.min(_strikes, HyTypePrinter.BLACKEST));
      _strikes++;
      _work.struck();
   }

   private void soundStrike() {
      if (_hasStrikeToSound) {
         _noises.writeNoise(_timing.lastStrike(), HardwareNoise.STRIKE, 1);
         _hasStrikeToSound = false;
      }
   }

   private void restoreTimingFrom(SnapshotReader reader) {
      _timing.rest();
      if (reader.has(GlobalMembersHyTypePrinter.TIMING)) {
         reader.openSection(GlobalMembersHyTypePrinter.TIMING);
         _timing.restoreFrom(reader);
         reader.closeSection();
      }
   }

   public HyTypePrinter() {
      _paper            = new HyTypePaper();
      _utilout          = (short) 0;
      _carriage         = 0;
      _strikes          = 0;
      _work             = new HyTypeWork();
      _timing           = new HyTypeTiming();
      _hasStrikeToSound = false;
      _silence          = new NoHardwareNoiseSink();
      _noises           = _silence;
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

   public final void plugged() {
      _timing.rest();
      _utilout          = GlobalMembersHyTypePrinter.NO_CURRENT;
      _hasStrikeToSound = false;
   }

   @Override
   public void outputLatched(long cycle, short word) {
      if (isStrobed(word, HyTypePrinter.RESTORE)) {
         restore(cycle);
      }
      if (isStrobed(word, HyTypePrinter.CARRIAGE_STROBE)) {
         moveCarriage(cycle, HyTypePrinter.displacementIn(word));
      }
      if (isStrobed(word, HyTypePrinter.PAPER_STROBE)) {
         feedPaper(cycle, HyTypePrinter.displacementIn(word));
      }
      if (isStrobed(word, HyTypePrinter.DAISY_STROBE)) {
         strike(cycle, word);
      }
      _utilout = word;
   }

   @Override
   public short inputLines(long cycle) {
      final int paper    = _timing.isPaperReady(cycle) ? 0 : HyTypePrinter.PAPER_STROBE;
      final int daisy    = _timing.isWheelReady(cycle) ? 0 : HyTypePrinter.DAISY_STROBE;
      final int carriage = _timing.isCarriageReady(cycle) ? 0 : HyTypePrinter.CARRIAGE_STROBE;
      return Word16.fromInt(HyTypePrinter.READY_WITHOUT_CHECK & 0xFFFF | paper | daisy | carriage);
   }

   public final HyTypeWork work() {
      return _work;
   }

   public final void startFrame(long cycle) {
      if (cycle >= _timing.lastStrike()) {
         soundStrike();
      }
      _work.startFrame();
   }

   public final void saveTo(SnapshotWriter writer) {
      _paper.saveTo(writer);
      writer.writeWord("UTILOUT", _utilout);
      writer.writeInt("carriage", _carriage);
      writer.writeInt("strikes", _strikes);
      writer.openSection(GlobalMembersHyTypePrinter.TIMING);
      _timing.saveTo(writer);
      writer.closeSection();
   }

   public final void restoreFrom(SnapshotReader reader) {
      _paper.restoreFrom(reader);
      _utilout  = reader.readWord("UTILOUT", _utilout);
      _carriage = reader.readInt("carriage", _carriage);
      _strikes  = reader.readInt("strikes", _strikes);
      restoreTimingFrom(reader);
      rest();
      _work.recover(_paper.letters());
   }

   public void dispose() {
   }

}
