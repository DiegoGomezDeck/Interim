package com.consultar.interim.host.hardwaresound;

import java.util.ArrayList;
import java.util.Arrays;

public class FanSound {

   private static final double START_SECONDS = 1;

   private final Waveform _tones;
   private final double   _framesPerSecond;
   private ShapedNoise    _air;
   private double         _turn;
   private double         _speed;

   public FanSound(Waveform tones, int framesPerSecond) {
      _tones           = tones;
      _framesPerSecond = framesPerSecond;
      _air             = new ShapedNoise(new ArrayList<>(Arrays.asList(-53.0, -47.0, -47.0, -51.0, -53.0, -59.0, -65.0)), GlobalMembersFanSound.SEED,
            framesPerSecond);
      _turn            = 0;
      _speed           = 0;
   }

   public final void startAtFullSpeed() {
      _speed = 1;
   }

   public final boolean isStill() {
      return _speed < GlobalMembersFanSound.STILL;
   }

   public final double next(boolean isPowered) {
      _speed += ((isPowered ? 1 : 0) - _speed) / (FanSound.START_SECONDS * _framesPerSecond);
      _turn  += _speed / _framesPerSecond;
      _turn  -= Math.floor(_turn);
      return (_tones.at(_turn) + _air.next()) * _speed * _speed;
   }

   public void dispose() {
   }

}
