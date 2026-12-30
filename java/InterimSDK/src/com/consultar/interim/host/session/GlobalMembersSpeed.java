package com.consultar.interim.host.session;

import com.consultar.interim.shared.SharedConversions;
import com.consultar.interim.timing.AltoTiming;

class GlobalMembersSpeed {

   static final double MILLIS_PER_SECOND      = 1000;
   static final double REAL_CYCLES_PER_SECOND = SharedConversions.toDouble(AltoTiming.CYCLES_PER_SECOND);
   static final double SHOWN_RATIO_STEPS      = 100;

}
