package com.consultar.interim.host.session;

public class SpeedMeter {

   private final double _windowMillis;
   private boolean      _started;
   private long         _startCycles;
   private double       _startMillis;
   private int          _frames;
   private double       _frameMillis;
   private Speed        _speed;

   private void startWindow(long cycles, double startMillis) {
      _started     = true;
      _startCycles = cycles;
      _startMillis = startMillis;
      _frames      = 0;
      _frameMillis = 0;
   }

   private void countFrame(double startMillis, double endMillis) {
      _frames++;
      _frameMillis += endMillis - startMillis;
   }

   private boolean windowIsOver(double startMillis) {
      return startMillis - _startMillis >= _windowMillis;
   }

   public SpeedMeter(double windowMillis) {
      _windowMillis = windowMillis;
      _started      = false;
      _startCycles  = 0;
      _startMillis  = 0;
      _frames       = 0;
      _frameMillis  = 0;
      _speed        = new Speed(0, windowMillis, 0, 0);
   }

   public final boolean frameRan(long cycles, double startMillis, double endMillis) {
      if (!_started) {
         startWindow(cycles, startMillis);
         return false;
      }
      countFrame(startMillis, endMillis);
      if (!windowIsOver(startMillis)) {
         return false;
      }
      _speed.measure(cycles - _startCycles, startMillis - _startMillis, _frames, _frameMillis);
      startWindow(cycles, startMillis);
      return true;
   }

   public final Speed speed() {
      return _speed;
   }

   public void dispose() {
   }

}
