package com.consultar.interim.host.room;

public class RowLanes {

   private double _above;
   private double _below;
   private double _beside;

   public RowLanes(double above, double below, double beside) {
      _above  = above;
      _below  = below;
      _beside = beside;
   }

   public static RowLanes none() {
      return new RowLanes(0, 0, 0);
   }

   public final double above() {
      return _above;
   }

   public final double below() {
      return _below;
   }

   public final double beside() {
      return _beside;
   }

   public final double height() {
      return _above + _below;
   }

   public void dispose() {
   }

}
