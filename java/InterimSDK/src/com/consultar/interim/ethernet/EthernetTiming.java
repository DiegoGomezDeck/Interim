package com.consultar.interim.ethernet;

import com.consultar.interim.timing.AltoTiming;

public interface EthernetTiming {

   public static final int  BIT_CYCLES             = 2;
   public static final int  WORD_BITS              = 16;
   public static final int  WORD_CYCLES            = EthernetTiming.BIT_CYCLES * EthernetTiming.WORD_BITS;
   public static final int  FIRST_WORD_CYCLES      = EthernetTiming.BIT_CYCLES + EthernetTiming.WORD_CYCLES;
   public static final long WORD_NANOSECONDS       = EthernetTiming.WORD_CYCLES * AltoTiming.CYCLE_NANOSECONDS;
   public static final long FIRST_WORD_NANOSECONDS = EthernetTiming.FIRST_WORD_CYCLES * AltoTiming.CYCLE_NANOSECONDS;

   void dispose();

}
