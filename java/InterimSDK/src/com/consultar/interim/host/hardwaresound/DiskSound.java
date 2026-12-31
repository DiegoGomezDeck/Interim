package com.consultar.interim.host.hardwaresound;

import java.util.ArrayList;
import java.util.Arrays;

public class DiskSound {

   public static final double  TURNS_PER_SECOND      = 25;
   private static final double FASTEST               = 29.3 / DiskSound.TURNS_PER_SECOND;
   private static final double GAINING_SECONDS       = 4.7;
   private static final double TURNS_LOST_PER_SECOND = 2.7;

   private final Waveform _tones;
   private final double   _framesPerSecond;
   private final double   _pace;
   private ShapedNoise    _air;
   private double         _turn;
   private double         _speed;

   public DiskSound(Waveform tones, final AltoVoice voice, int framesPerSecond) {
      _tones           = tones;
      _framesPerSecond = framesPerSecond;
      _pace            = voice.pace();
      _air             = new ShapedNoise(new ArrayList<>(Arrays.asList(-52.0, -44.0, -42.0, -48.0, -49.0, -55.0, -63.0)),
            voice.seedFrom(GlobalMembersDiskSound.SEED), framesPerSecond);
      _turn            = voice.firstTurn();
      _speed           = 0;
   }

   public final void startAtFullSpeed() {
      _speed = 1;
   }

   public final boolean isStill() {
      return _speed <= 0;
   }

   public final boolean isAtFullSpeed() {
      return _speed >= 1;
   }

   public final double next(boolean isPowered) {
      if (isPowered) {
         _speed = Math.min(1.0, _speed + (DiskSound.FASTEST - _speed) / (DiskSound.GAINING_SECONDS * _framesPerSecond));
      }
      else {
         _speed = Math.max(0.0, _speed - DiskSound.TURNS_LOST_PER_SECOND / DiskSound.TURNS_PER_SECOND / _framesPerSecond);
      }
      _turn += _speed * _pace * DiskSound.TURNS_PER_SECOND / _framesPerSecond;
      _turn -= Math.floor(_turn);
      return (_tones.at(_turn) + _air.next()) * _speed * _speed;
   }

   public void dispose() {
   }

}
