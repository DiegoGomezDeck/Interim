package com.consultar.interim.host.hardwaresound;

import java.util.ArrayList;
import java.util.Arrays;

public class DoverSound {

   private static final double START_SECONDS = 0.25;
   private static final double STOP_SECONDS  = 0.6;

   private final int   _framesPerSecond;
   private ShapedNoise _air;
   private double      _speed;

   public DoverSound(final AltoVoice voice, int framesPerSecond) {
      _framesPerSecond = framesPerSecond;
      _air             = new ShapedNoise(new ArrayList<>(Arrays.asList(-35.0, -29.0, -30.0, -33.5, -44.0, -53.0, -64.0)),
            voice.seedFrom(GlobalMembersDoverSound.SEED), framesPerSecond);
      _speed           = 0;
   }

   // public DoverSound(final DoverSound unused1) { /* no implementation */ }

   // public final DoverSound operator=(final DoverSound unused1) { /* no implementation */ }

   public final boolean isStill() {
      return _speed < GlobalMembersDoverSound.STILL;
   }

   public final double next(boolean isPrinting) {
      _speed += ((isPrinting ? 1 : 0) - _speed) / ((isPrinting ? DoverSound.START_SECONDS : DoverSound.STOP_SECONDS) * _framesPerSecond);
      return _air.next() * _speed * _speed;
   }

   public void dispose() {
   }

}
