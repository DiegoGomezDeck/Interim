package com.consultar.interim.host.panels;

public class PageSize {

   private double _width;
   private double _height;

   public PageSize(double width, double height) {
      _width  = width;
      _height = height;
   }

   public final double width() {
      return _width;
   }

   public final double height() {
      return _height;
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof PageSize)) {
         return false;
      }
      final PageSize other = (PageSize) object;
      return _width == other._width && _height == other._height;
   }

   @Override
   public int hashCode() {
      int hash = Double.hashCode(_width + 0.0);
      hash = 31 * hash + Double.hashCode(_height + 0.0);
      return hash;
   }

   public void dispose() {
   }

}
