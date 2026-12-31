package com.consultar.interim.host.hardwaresound;

public class StrikeBurst extends NoiseBurst {

   private final double _loudness;
   private final double _ringSeconds;

   @Override
   protected double loudnessAt(double second) {
      return _loudness * SoundMath.fall(second, _ringSeconds);
   }

   @Override
   protected double seconds() {
      return 8 * _ringSeconds;
   }

   public StrikeBurst(double decibels, double ringSeconds, long firstFrame, int framesPerSecond) {
      super(firstFrame, framesPerSecond);
      _loudness    = SoundMath.decibels(decibels);
      _ringSeconds = ringSeconds;
   }

}
