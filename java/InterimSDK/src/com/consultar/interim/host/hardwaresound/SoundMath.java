package com.consultar.interim.host.hardwaresound;

public class SoundMath {

   public static final double TURN = 6.283185307179586;

   public static double decibels(double value) {
      return Math.pow(10.0, value / 20);
   }

   public static double fall(double seconds, double fallSeconds) {
      return Math.exp(-seconds / fallSeconds);
   }

   public void dispose() {
   }

}
