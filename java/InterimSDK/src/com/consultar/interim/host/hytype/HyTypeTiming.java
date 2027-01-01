package com.consultar.interim.host.hytype;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.AltoTiming;

public class HyTypeTiming {

   private static final int WHEEL_START_MICROS     = 18000;
   private static final int PETAL_MICROS           = 400;
   private static final int WHEEL_SETTLING_MICROS  = 4000;
   private static final int HAMMER_MICROS          = 2300;
   private static final int WHEEL_RELEASE_MICROS   = HyTypeTiming.HAMMER_MICROS + 1900;
   private static final int MOTION_RELEASE_MICROS  = HyTypeTiming.HAMMER_MICROS + 1000;
   private static final int RIBBON_ADVANCE_MICROS  = 16000;
   private static final int CARRIAGE_START_MICROS  = 10000;
   private static final int CARRIAGE_STEP_MICROS   = 489;
   private static final int CARRIAGE_SETTLE_MICROS = 2000;
   private static final int PAPER_STEP_MICROS      = 5000;
   private static final int PAPER_SETTLING_MICROS  = 45000;
   private static final int RESTORE_MICROS         = 4000000;

   private int  _petal;
   private long _wheelReady;
   private long _carriageReady;
   private long _paperReady;
   private long _motionReleased;
   private long _ribbonAdvanced;
   private long _lastStrike;

   private static long cyclesIn(long micros) {
      return AltoTiming.cyclesIn(micros * GlobalMembersHyTypeTiming.NANOSECONDS_PER_MICRO);
   }

   private static long wheelMicros(int petals) {
      return (petals == 0 ? 0 : HyTypeTiming.WHEEL_START_MICROS + petals * HyTypeTiming.PETAL_MICROS) + HyTypeTiming.WHEEL_SETTLING_MICROS;
   }

   private static long carriageMicros(int displacement) {
      return (displacement == 0 ? 0 : HyTypeTiming.CARRIAGE_START_MICROS + Math.abs(displacement) * HyTypeTiming.CARRIAGE_STEP_MICROS)
            + HyTypeTiming.CARRIAGE_SETTLE_MICROS;
   }

   private static long paperMicros(int displacement) {
      return Math.abs(displacement) * HyTypeTiming.PAPER_STEP_MICROS + HyTypeTiming.PAPER_SETTLING_MICROS;
   }

   public HyTypeTiming() {
      _petal          = DaisyWheel.ZERO_PETAL;
      _wheelReady     = 0;
      _carriageReady  = 0;
      _paperReady     = 0;
      _motionReleased = 0;
      _ribbonAdvanced = 0;
      _lastStrike     = 0;
   }

   // public HyTypeTiming(final HyTypeTiming unused1) { /* no implementation */ }

   // public final HyTypeTiming operator=(final HyTypeTiming unused1) { /* no implementation */ }

   public final void rest() {
      _petal          = DaisyWheel.ZERO_PETAL;
      _wheelReady     = 0;
      _carriageReady  = 0;
      _paperReady     = 0;
      _motionReleased = 0;
      _ribbonAdvanced = 0;
      _lastStrike     = 0;
   }

   public final void restore(long cycle) {
      final long restored = cycle + HyTypeTiming.cyclesIn(HyTypeTiming.RESTORE_MICROS);
      rest();
      _wheelReady    = restored;
      _carriageReady = restored;
      _paperReady    = restored;
   }

   public final void moveCarriage(long cycle, int displacement) {
      final long start = Math.max(cycle, Math.max(_carriageReady, _motionReleased));
      _carriageReady = start + HyTypeTiming.cyclesIn(HyTypeTiming.carriageMicros(displacement));
   }

   public final void feedPaper(long cycle, int displacement) {
      final long start = Math.max(cycle, Math.max(_paperReady, _motionReleased));
      _paperReady = start + HyTypeTiming.cyclesIn(HyTypeTiming.paperMicros(displacement));
   }

   public final void strike(long cycle, int character) {
      final int  petal   = DaisyWheel.petalOf(character);
      final long settled = Math.max(cycle, _wheelReady) + HyTypeTiming.cyclesIn(HyTypeTiming.wheelMicros(DaisyWheel.petalsBetween(_petal, petal)));
      _petal          = petal;
      _lastStrike     = Math.max(Math.max(settled, _ribbonAdvanced), Math.max(_carriageReady, _paperReady));
      _motionReleased = _lastStrike + HyTypeTiming.cyclesIn(HyTypeTiming.MOTION_RELEASE_MICROS);
      _wheelReady     = _lastStrike + HyTypeTiming.cyclesIn(HyTypeTiming.WHEEL_RELEASE_MICROS);
      _ribbonAdvanced = _lastStrike + HyTypeTiming.cyclesIn(HyTypeTiming.RIBBON_ADVANCE_MICROS);
   }

   public final long lastStrike() {
      return _lastStrike;
   }

   public final boolean isWheelReady(long cycle) {
      return cycle >= _wheelReady;
   }

   public final boolean isCarriageReady(long cycle) {
      return cycle >= _carriageReady;
   }

   public final boolean isPaperReady(long cycle) {
      return cycle >= _paperReady;
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeInt("petal", _petal);
      writer.writeLong("wheelReady", _wheelReady);
      writer.writeLong("carriageReady", _carriageReady);
      writer.writeLong("paperReady", _paperReady);
      writer.writeLong("motionReleased", _motionReleased);
      writer.writeLong("ribbonAdvanced", _ribbonAdvanced);
      writer.writeLong("lastStrike", _lastStrike);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _petal          = reader.readInt("petal", _petal);
      _wheelReady     = reader.readLong("wheelReady", _wheelReady);
      _carriageReady  = reader.readLong("carriageReady", _carriageReady);
      _paperReady     = reader.readLong("paperReady", _paperReady);
      _motionReleased = reader.readLong("motionReleased", _motionReleased);
      _ribbonAdvanced = reader.readLong("ribbonAdvanced", _ribbonAdvanced);
      _lastStrike     = reader.readLong("lastStrike", _lastStrike);
   }

   public void dispose() {
   }

}
