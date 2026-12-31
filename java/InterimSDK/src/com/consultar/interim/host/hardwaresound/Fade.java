package com.consultar.interim.host.hardwaresound;

public class Fade {

   private final double _frames;
   private double       _loudness;

   public Fade(double loudness, double seconds, int framesPerSecond) {
      _frames   = seconds * framesPerSecond;
      _loudness = loudness;
   }

   public final double next(boolean isHeard) {
      _loudness += ((isHeard ? 1 : 0) - _loudness) / _frames;
      return _loudness;
   }

   public void dispose() {
   }

}
