package com.consultar.interim.host.hytype;

public class HyTypeStrike {

   private double _across;
   private double _down;

   public HyTypeStrike(double across, double down) {
      _across = across;
      _down   = down;
   }

   public final double across() {
      return _across;
   }

   public final double down() {
      return _down;
   }

   public void dispose() {
   }

}
