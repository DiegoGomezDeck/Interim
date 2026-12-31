package com.consultar.interim.host.hardwaresound;

public class Tone {

   private int    _harmonic;
   private double _decibels;

   public Tone(int harmonic, double decibels) {
      _harmonic = harmonic;
      _decibels = decibels;
   }

   public final double at(double turn) {
      return SoundMath.decibels(_decibels) * Math.sqrt(2.0) * Math.sin(SoundMath.TURN * _harmonic * turn);
   }

   public void dispose() {
   }

}
