package com.consultar.interim.javadesktop;

import com.consultar.interim.host.session.*;

class MillisClockFake implements MillisClock {

   private double _nowMillis = 0;

   void setNowMillis(final double nowMillis) {
      _nowMillis = nowMillis;
   }

   @Override
   public void dispose() {
   }

   @Override
   public double nowMillis() {
      return _nowMillis;
   }

}
