package com.consultar.interim.host.session;

import com.consultar.interim.shared.SharedConversions;
import com.consultar.interim.shared.SharedMath;

public class Speed {

   private long   _cycles;
   private double _millis;
   private int    _frames;
   private double _frameMillis;

   public Speed(long cycles, double millis, int frames, double frameMillis) {
      _cycles      = cycles;
      _millis      = millis;
      _frames      = frames;
      _frameMillis = frameMillis;
   }

   public Speed(final Speed other) {
      _cycles      = other._cycles;
      _millis      = other._millis;
      _frames      = other._frames;
      _frameMillis = other._frameMillis;
   }

   // public final Speed operator=(final Speed other) { /* no implementation */ }

   public final void measure(long cycles, double millis, int frames, double frameMillis) {
      _cycles      = cycles;
      _millis      = millis;
      _frames      = frames;
      _frameMillis = frameMillis;
   }

   public final long cycles() {
      return _cycles;
   }

   public final double millis() {
      return _millis;
   }

   public final double cyclesPerSecond() {
      return SharedConversions.toDouble(_cycles) * GlobalMembersSpeed.MILLIS_PER_SECOND / _millis;
   }

   public final double realTimeRatio() {
      return cyclesPerSecond() / GlobalMembersSpeed.REAL_CYCLES_PER_SECOND;
   }

   public final boolean isBelowRealTime() {
      return SharedMath.round(realTimeRatio() * GlobalMembersSpeed.SHOWN_RATIO_STEPS) < GlobalMembersSpeed.SHOWN_RATIO_STEPS;
   }

   public final double millisPerFrame() {
      return _frameMillis / _frames;
   }

   public void dispose() {
   }

}
