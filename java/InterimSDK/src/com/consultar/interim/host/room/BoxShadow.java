package com.consultar.interim.host.room;

public class BoxShadow {

   private double _unit;

   public static final double OPACITY = 0.55;

   public BoxShadow(double unit) {
      _unit = unit;
   }

   public static BoxShadow none() {
      return new BoxShadow(0);
   }

   public final boolean isNone() {
      return _unit == 0;
   }

   public final double x() {
      return GlobalMembersBoxShadow.TO_THE_RIGHT * _unit;
   }

   public final double y() {
      return GlobalMembersBoxShadow.DOWN * _unit;
   }

   public final double blur() {
      return GlobalMembersBoxShadow.BLUR * _unit;
   }

   public final BoxShadow scaledBy(double scale) {
      return new BoxShadow(_unit * scale);
   }

   public void dispose() {
   }

}
