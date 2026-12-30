package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.*;

class SystemMillisClock_JavaDesktopTest {

   private static final double NANOSECONDS_PER_MILLI = 1e6;

   private static double systemMillis() {
      return System.nanoTime() / NANOSECONDS_PER_MILLI;
   }

   @Test
   void theTimeIsTheMillisecondsOfTheJavaVirtualMachineMonotonicClockWithTheirFraction() {
      final SystemMillisClock_JavaDesktop clock  = new SystemMillisClock_JavaDesktop();
      final double                        before = systemMillis();
      final double                        now    = clock.nowMillis();
      final double                        after  = systemMillis();
      assertTrue((before <= now) && (now <= after), before + " <= " + now + " <= " + after);
   }

}
