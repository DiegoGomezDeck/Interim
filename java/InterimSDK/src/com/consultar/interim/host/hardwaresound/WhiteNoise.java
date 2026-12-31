package com.consultar.interim.host.hardwaresound;

import com.consultar.interim.shared.SharedConversions;

public class WhiteNoise {

   private static final long MULTIPLIER = 48271;
   private static final long MODULUS    = 2147483647;

   private long _state;

   public WhiteNoise(int seed) {
      _state = seed;
   }

   public final double next() {
      _state = _state * WhiteNoise.MULTIPLIER % WhiteNoise.MODULUS;
      return 2.0 * SharedConversions.toDouble(_state) / WhiteNoise.MODULUS - 1.0;
   }

   public void dispose() {
   }

}
