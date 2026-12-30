package com.consultar.interim.host.session;

import com.consultar.interim.shared.SharedConversions;

public class RealTimePacer {

   public static final double MAX_FRAME_MILLIS = 50;

   private boolean _started;
   private double  _previousMillis;
   private double  _owedCycles;

   private double millisSincePreviousFrame(double nowMillis) {
      final double elapsedMillis = _started ? nowMillis - _previousMillis : GlobalMembersRealTimePacer.NO_MILLIS;
      _started        = true;
      _previousMillis = nowMillis;
      return elapsedMillis;
   }

   private int takeWholeOwedCycles() {
      final int wholeCycles = SharedConversions.truncated(_owedCycles);
      _owedCycles -= wholeCycles;
      return wholeCycles;
   }

   public RealTimePacer() {
      _started        = false;
      _previousMillis = 0;
      _owedCycles     = 0;
   }

   public final int cyclesFor(double nowMillis) {
      _owedCycles += Math.max(GlobalMembersRealTimePacer.NO_MILLIS, Math.min(millisSincePreviousFrame(nowMillis), RealTimePacer.MAX_FRAME_MILLIS))
            * GlobalMembersRealTimePacer.CYCLES_PER_SECOND / GlobalMembersRealTimePacer.MILLIS_PER_SECOND;
      return takeWholeOwedCycles();
   }

   public void dispose() {
   }

}
