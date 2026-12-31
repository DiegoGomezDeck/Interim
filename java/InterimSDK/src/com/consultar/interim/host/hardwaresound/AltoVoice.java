package com.consultar.interim.host.hardwaresound;

public class AltoVoice {

   private static final int    SEEDS_BETWEEN_ALTOS = 10007;
   private static final double GOLDEN_RATIO        = 0.618033988749895;
   private static final double WIDEST_PACE         = 0.01;

   private final int _alto;

   private double share() {
      final double turns = _alto * AltoVoice.GOLDEN_RATIO;
      return turns - Math.floor(turns);
   }

   public AltoVoice(int alto) {
      _alto = alto;
   }

   public final int seedFrom(int seed) {
      return seed + _alto * AltoVoice.SEEDS_BETWEEN_ALTOS;
   }

   public final double firstTurn() {
      return share();
   }

   public final double pace() {
      final double share = this.share();
      return 1 + AltoVoice.WIDEST_PACE * (share < 0.5 ? share : share - 1);
   }

   public void dispose() {
   }

}
