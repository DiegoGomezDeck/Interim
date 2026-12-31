package com.consultar.interim.activity;

public class AudioActivity {

   private int _samples;
   private int _lowest;
   private int _highest;

   public AudioActivity() {
      _samples = 0;
      _lowest  = 0;
      _highest = 0;
   }

   public final int samples() {
      return _samples;
   }

   public final int swing() {
      return _highest - _lowest;
   }

   public final void countSample(short sample) {
      final int level = sample & 0xFFFF;
      if (_samples == 0 || level < _lowest) {
         _lowest = level;
      }
      if (_samples == 0 || level > _highest) {
         _highest = level;
      }
      _samples++;
   }

   public final void clear() {
      _samples = 0;
      _lowest  = 0;
      _highest = 0;
   }

   public void dispose() {
   }

}
