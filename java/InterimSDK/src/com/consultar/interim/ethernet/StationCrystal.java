package com.consultar.interim.ethernet;

import com.consultar.interim.words.Conversions;

public class StationCrystal {

   private static final int CYCLES_IN_A_MILLION      = 1000000;
   private static final int TOLERANCE_PER_MILLION    = 200;
   private static final int NEXT_STATION_PER_MILLION = 61;
   private static final int NEVER                    = 0x7FFFFFFF;

   private final int _gainedPerMillion;

   public StationCrystal(int station) {
      _gainedPerMillion = station * StationCrystal.NEXT_STATION_PER_MILLION % StationCrystal.TOLERANCE_PER_MILLION;
   }

   public final int cyclesToNextGain(long cycles) {
      if (_gainedPerMillion == 0) {
         return StationCrystal.NEVER;
      }
      final int period = StationCrystal.CYCLES_IN_A_MILLION / _gainedPerMillion;
      return period - 1 - Conversions.lowIntOf(cycles % period);
   }

   public void dispose() {
   }

}
