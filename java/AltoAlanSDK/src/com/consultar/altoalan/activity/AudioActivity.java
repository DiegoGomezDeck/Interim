package com.consultar.altoalan.activity;

public class AudioActivity {

   private int _samples;

   public AudioActivity() {
      _samples = 0;
   }

   public final int samples() {
      return _samples;
   }

   public final void countSample() {
      _samples++;
   }

   public final void clear() {
      _samples = 0;
   }

   public void dispose() {
   }

}
