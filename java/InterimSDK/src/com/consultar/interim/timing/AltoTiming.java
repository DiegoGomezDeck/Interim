package com.consultar.interim.timing;

public class AltoTiming {

   public static final long NANOSECONDS_PER_MILLI  = 1000000;
   public static final long NANOSECONDS_PER_SECOND = 1000000000;
   public static final long CYCLE_NANOSECONDS      = 170;
   public static final long FIELD_NANOSECONDS      = 16660000;
   public static final long FIELD_CYCLES           = AltoTiming.FIELD_NANOSECONDS / AltoTiming.CYCLE_NANOSECONDS;

   public static long cyclesIn(long nanoseconds) {
      return nanoseconds / AltoTiming.CYCLE_NANOSECONDS;
   }

   public void dispose() {
   }

}
