package com.consultar.interim.host.audio;

public class StampedSample {

   private long  _cycle;
   private short _sample;

   public StampedSample(long cycle, short sample) {
      _cycle  = cycle;
      _sample = sample;
   }

   public final void restamp(long cycle, short sample) {
      _cycle  = cycle;
      _sample = sample;
   }

   public final long cycle() {
      return _cycle;
   }

   public final short sample() {
      return _sample;
   }

   public void dispose() {
   }

}
