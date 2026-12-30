package com.consultar.interim.host.panels;

public class PagePoint {

   private double _x;
   private double _y;

   public PagePoint(double x, double y) {
      _x = x;
      _y = y;
   }

   public final double x() {
      return _x;
   }

   public final double y() {
      return _y;
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof PagePoint)) {
         return false;
      }
      final PagePoint other = (PagePoint) object;
      return _x == other._x && _y == other._y;
   }

   @Override
   public int hashCode() {
      int hash = Double.hashCode(_x + 0.0);
      hash = 31 * hash + Double.hashCode(_y + 0.0);
      return hash;
   }

   public void dispose() {
   }

}
