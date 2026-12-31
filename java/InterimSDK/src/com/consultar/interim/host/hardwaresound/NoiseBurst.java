package com.consultar.interim.host.hardwaresound;

import com.consultar.interim.shared.SharedConversions;

public abstract class NoiseBurst {

   private final long   _firstFrame;
   private final double _framesPerSecond;

   private double secondsAt(long frame) {
      return SharedConversions.toDouble(frame - _firstFrame) / _framesPerSecond;
   }

   protected abstract double loudnessAt(double second);

   protected abstract double seconds();

   public NoiseBurst(long firstFrame, int framesPerSecond) {
      _firstFrame      = firstFrame;
      _framesPerSecond = framesPerSecond;
   }

   public void dispose() {
   }

   public final double loudness(long frame) {
      return frame < _firstFrame ? 0 : loudnessAt(secondsAt(frame));
   }

   public final boolean isOver(long frame) {
      return secondsAt(frame) > seconds();
   }

}
