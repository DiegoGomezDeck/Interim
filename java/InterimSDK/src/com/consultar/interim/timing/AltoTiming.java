package com.consultar.interim.timing;

public class AltoTiming {

   public static final long NANOSECONDS_PER_MILLI     = 1000000;
   public static final long NANOSECONDS_PER_SECOND    = 1000000000;
   public static final long OSCILLATOR_HERTZ          = 29400000;
   public static final long CYCLE_OSCILLATIONS        = 5;
   public static final long CYCLES_PER_SECOND         = AltoTiming.OSCILLATOR_HERTZ / AltoTiming.CYCLE_OSCILLATIONS;
   public static final long NOMINAL_CYCLE_NANOSECONDS = 170;
   public static final int  MRT_WAKEUP_CYCLES         = 224;
   public static final long SCANLINE_NANOSECONDS      = AltoTiming.MRT_WAKEUP_CYCLES * AltoTiming.NOMINAL_CYCLE_NANOSECONDS;
   public static final int  FRAME_SCANLINES           = 875;
   public static final int  FIELD_CYCLES              = AltoTiming.FRAME_SCANLINES * AltoTiming.MRT_WAKEUP_CYCLES / 2;

   public static long cyclesIn(long nanoseconds) {
      return nanoseconds / AltoTiming.NOMINAL_CYCLE_NANOSECONDS;
   }

   public static long schedulerNanoseconds(long nanoseconds) {
      return nanoseconds * AltoTiming.NOMINAL_CYCLE_NANOSECONDS * AltoTiming.CYCLES_PER_SECOND / AltoTiming.NANOSECONDS_PER_SECOND;
   }

   public void dispose() {
   }

}
