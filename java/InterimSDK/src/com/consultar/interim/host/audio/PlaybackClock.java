package com.consultar.interim.host.audio;

import com.consultar.interim.timing.AltoTiming;

public class PlaybackClock {

   private final long _cycleUnits;
   private long       _cycle;
   private long       _units;

   public PlaybackClock(int framesPerSecond) {
      _cycleUnits = framesPerSecond;
      _cycle      = 0;
      _units      = 0;
   }

   public final long cycle() {
      return _cycle;
   }

   public final void advance() {
      _units += AltoTiming.CYCLES_PER_SECOND;
      _cycle += _units / _cycleUnits;
      _units %= _cycleUnits;
   }

   public final void moveTo(long cycle) {
      _cycle = cycle;
      _units = 0;
   }

   public void dispose() {
   }

}
