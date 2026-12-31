package com.consultar.interim.host.hardwaresound;

import com.consultar.interim.host.audio.ResamplingAudioSink;
import com.consultar.interim.timing.AltoTiming;

public class NoiseSchedule {

   private final int _framesPerSecond;
   private long      _frame;
   private long      _anchorFrame;
   private long      _anchorCycle;

   private long framesIn(long cycles) {
      return cycles * _framesPerSecond / AltoTiming.CYCLES_PER_SECOND;
   }

   private long expectedFrameOf(long cycle) {
      return _anchorFrame + framesIn(cycle - _anchorCycle);
   }

   public NoiseSchedule(int framesPerSecond) {
      _framesPerSecond = framesPerSecond;
      _frame           = 0;
      _anchorFrame     = 0;
      _anchorCycle     = 0;
   }

   public final long frame() {
      return _frame;
   }

   public final void advance() {
      _frame++;
   }

   public final boolean isTooFarAhead(long cycle) {
      return expectedFrameOf(cycle) > _frame + framesIn(ResamplingAudioSink.MAX_LEAD_CYCLES);
   }

   public final long frameOf(long cycle) {
      final long frame = expectedFrameOf(cycle);
      if (frame < _frame || isTooFarAhead(cycle)) {
         _anchorFrame = _frame + framesIn(ResamplingAudioSink.LATENCY_CYCLES);
         _anchorCycle = cycle;
         return _anchorFrame;
      }
      return frame;
   }

   public void dispose() {
   }

}
