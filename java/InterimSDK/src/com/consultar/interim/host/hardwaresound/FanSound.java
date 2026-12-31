package com.consultar.interim.host.hardwaresound;

import java.util.ArrayList;
import java.util.Arrays;

public class FanSound {

   private static final double START_SECONDS = 1;

   private final Waveform _tones;
   private final double   _framesPerSecond;
   private final double   _pace;
   private ShapedNoise    _air;
   private double         _turn;
   private double         _speed;

   public FanSound(Waveform tones, final AltoVoice voice, int framesPerSecond) {
      _tones           = tones;
      _framesPerSecond = framesPerSecond;
      _pace            = voice.pace();
      _air             = new ShapedNoise(new ArrayList<>(Arrays.asList(-53.0, -47.0, -47.0, -51.0, -53.0, -59.0, -65.0)),
            voice.seedFrom(GlobalMembersFanSound.SEED), framesPerSecond);
      _turn            = voice.firstTurn();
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
      _turn  += _speed * _pace / _framesPerSecond;
      _turn  -= Math.floor(_turn);
      return (_tones.at(_turn) + _air.next()) * _speed * _speed;
   }

   public void dispose() {
   }

}
