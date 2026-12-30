package com.consultar.interim.host.room;

public class SpreadingWidth {

   private double _least;
   private double _way;
   private double _gap;

   private SpreadingWidth(double least, double way, double gap) {
      _least = least;
      _way   = way;
      _gap   = gap;
   }

   public static SpreadingWidth none() {
      return new SpreadingWidth(0, 0, 0);
   }

   public static SpreadingWidth fixed(double width) {
      return new SpreadingWidth(width, 0, 0);
   }

   public static SpreadingWidth from(double least, double way, double gap) {
      return new SpreadingWidth(least, way, gap);
   }

   public final boolean isNone() {
      return _least == 0 && !spreads();
   }

   public final boolean spreads() {
      return _way > 0;
   }

   public final double least() {
      return _least;
   }

   public final double leastAt(double zoom) {
      return _least * zoom;
   }

   public final double widestAt(double zoom) {
      return (_least + _way) * zoom + _gap;
   }

   public final double within(double room, double zoom) {
      return Math.max(leastAt(zoom), Math.min(room, widestAt(zoom)));
   }

   public void dispose() {
   }

}
