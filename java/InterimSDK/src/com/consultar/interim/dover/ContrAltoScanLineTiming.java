package com.consultar.interim.dover;

import com.consultar.interim.timing.AltoTiming;

public class ContrAltoScanLineTiming implements ScanLineTiming {

   private static final long SCAN_LINES_PER_SECOND = 3500;

   @Override
   public long scanLineNanoseconds() {
      return AltoTiming.NANOSECONDS_PER_SECOND / ContrAltoScanLineTiming.SCAN_LINES_PER_SECOND;
   }

   public void dispose() {
   }

}
