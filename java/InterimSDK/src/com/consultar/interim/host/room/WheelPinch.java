package com.consultar.interim.host.room;

public class WheelPinch {

   private static final double DELTA_OF_A_NATURAL_SCALE = 100;
   private static final double REST_MILLIS              = 300;

   private PinchGesture _gesture;
   private double       _delta;
   private double       _lastMillis;

   public WheelPinch() {
      _gesture    = new PinchGesture();
      _delta      = 0;
      _lastMillis = 0;
   }

   public final PinchTurn turned(double delta, double millis) {
      if (millis - _lastMillis > WheelPinch.REST_MILLIS) {
         _gesture.began();
         _delta = 0;
      }
      _lastMillis  = millis;
      _delta      += delta;
      return _gesture.changed(Math.exp(-_delta / WheelPinch.DELTA_OF_A_NATURAL_SCALE));
   }

   public void dispose() {
   }

}
