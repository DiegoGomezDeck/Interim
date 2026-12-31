package com.consultar.interim.host.hardwaresound;

public class SeekBurst extends NoiseBurst {

   private static final double LOUDEST_MEASURED_TRACKS = 26;
   private static final double LOUDEST                 = 1.4;
   private static final double ECHO_SECONDS            = 0.022;

   private final double _risingSeconds;
   private final double _travelSeconds;
   private final double _loudness;

   private static double travelSecondsOf(int tracks) {
      return 0.015 + 0.0086 * Math.sqrt((double) tracks);
   }

   @Override
   protected double loudnessAt(double second) {
      final double moving = Math.sin(SoundMath.TURN / 4 * Math.min(second / _risingSeconds, 1.0));
      return _loudness * moving * moving * SoundMath.fall(Math.max(second - _risingSeconds, 0.0), SeekBurst.ECHO_SECONDS);
   }

   @Override
   protected double seconds() {
      return _travelSeconds + 5 * SeekBurst.ECHO_SECONDS;
   }

   public SeekBurst(int tracks, long firstFrame, int framesPerSecond) {
      super(firstFrame, framesPerSecond);
      _risingSeconds = SeekBurst.travelSecondsOf(tracks) * 0.6;
      _travelSeconds = SeekBurst.travelSecondsOf(tracks);
      _loudness      = 1.1 * Math.min(SeekBurst.LOUDEST, Math.sqrt(tracks / SeekBurst.LOUDEST_MEASURED_TRACKS));
   }

}
