package com.consultar.interim.input;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.AltoTiming;
import com.consultar.interim.words.Conversions;
import com.consultar.interim.words.Word16;

public class KeySettling {

   public static final long SETTLED_CYCLES = 6 * AltoTiming.FIELD_CYCLES;
   private static final int SETTLING_WORDS = 2;

   private long   _cycles;
   private long[] _settledAt = new long[61];
   private long   _keysSettledAt;
   private long   _modifiersSettledAt;

   private static boolean isModifier(AltoKey key) {
      return key == AltoKey.SHIFT_LEFT || key == AltoKey.SHIFT_RIGHT || key == AltoKey.CTRL || key == AltoKey.LOCK;
   }

   private int settlingCycles(int key) {
      final long cycles = _settledAt[key] - _cycles;
      return cycles > 0 ? Conversions.lowIntOf(cycles) : 0;
   }

   private void settleAt(AltoKey key, long cycle) {
      _settledAt[key.getValue()] = cycle;
      if (cycle > _keysSettledAt) {
         _keysSettledAt = cycle;
      }
      if (KeySettling.isModifier(key) && cycle > _modifiersSettledAt) {
         _modifiersSettledAt = cycle;
      }
   }

   public KeySettling() {
      _cycles             = 0;
      _keysSettledAt      = 0;
      _modifiersSettledAt = 0;
      for (int key = 0; key < Keyboard.KEY_COUNT; key++) {
         _settledAt[key] = 0;
      }
   }

   public final void keyChanged(AltoKey key) {
      settleAt(key, _cycles + KeySettling.SETTLED_CYCLES);
   }

   public final boolean isReadyFor(AltoKey key) {
      if (KeySettling.isModifier(key)) {
         return isAtRest();
      }
      return _cycles >= _settledAt[key.getValue()] && _cycles >= _modifiersSettledAt;
   }

   public final boolean isAtRest() {
      return _cycles >= _keysSettledAt;
   }

   public final void elapse(int cycles) {
      _cycles += cycles;
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openBlock("settlingCycles");
      for (int key = 0; key < Keyboard.KEY_COUNT; key++) {
         final int cycles = settlingCycles(key);
         writer.appendWord(Word16.fromInt(cycles / Word16.MODULUS));
         writer.appendWord(Word16.fromInt(cycles % Word16.MODULUS));
      }
      writer.closeBlock();
   }

   public final void restoreFrom(SnapshotReader reader) {
      _keysSettledAt      = _cycles;
      _modifiersSettledAt = _cycles;
      reader.openBlock("settlingCycles", KeySettling.SETTLING_WORDS * Keyboard.KEY_COUNT);
      for (int key = 0; key < Keyboard.KEY_COUNT; key++) {
         final int high = reader.nextWord((short) 0) & 0xFFFF;
         final int low  = reader.nextWord((short) 0) & 0xFFFF;
         settleAt(AltoKey.forValue(key), _cycles + (long) high * Word16.MODULUS + low);
      }
      reader.closeBlock();
   }

   public void dispose() {
   }

}
