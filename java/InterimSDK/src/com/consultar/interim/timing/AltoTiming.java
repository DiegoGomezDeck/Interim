package com.consultar.interim.timing;

public class AltoTiming {

   public static final long NANOSECONDS_PER_MILLI  = 1000000;
   public static final long NANOSECONDS_PER_SECOND = 1000000000;
   public static final long OSCILLATOR_HERTZ       = 29400000;
   public static final long CYCLE_OSCILLATIONS     = 5;
   public static final long CYCLES_PER_SECOND      = AltoTiming.OSCILLATOR_HERTZ / AltoTiming.CYCLE_OSCILLATIONS;
   public static final long CYCLE_NANOSECONDS      = 170;
   public static final long FIELD_NANOSECONDS      = 16660000;
   public static final long FIELD_CYCLES           = AltoTiming.FIELD_NANOSECONDS / AltoTiming.CYCLE_NANOSECONDS;

   public static long cyclesIn(long nanoseconds) {
      return nanoseconds / AltoTiming.CYCLE_NANOSECONDS;
   }

   public static long clockTime(long nanoseconds) {
      return nanoseconds * AltoTiming.CYCLE_NANOSECONDS * AltoTiming.CYCLES_PER_SECOND / AltoTiming.NANOSECONDS_PER_SECOND;
   }

   public void dispose() {
   }

}
