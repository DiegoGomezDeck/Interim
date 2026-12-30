package com.consultar.interim.javadesktop;

import com.consultar.interim.host.session.*;

public class SystemMillisClock_JavaDesktop implements MillisClock {

   private static final double NANOSECONDS_PER_MILLI = 1e6;

   @Override
   public void dispose() {
   }

   @Override
   public double nowMillis() {
      return System.nanoTime() / NANOSECONDS_PER_MILLI;
   }

}
