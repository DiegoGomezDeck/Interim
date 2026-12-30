package com.consultar.interim.host.panels;

import java.util.Objects;

public class PageRect {

   private PagePoint _corner;
   private PageSize  _size;

   public PageRect(double x, double y, double width, double height) {
      _corner = new PagePoint(x, y);
      _size   = new PageSize(width, height);
   }

   public PageRect(final PagePoint corner, final PageSize size) {
      _corner = corner;
      _size   = size;
   }

   public final double minX() {
      return _corner.x();
   }

   public final double minY() {
      return _corner.y();
   }

   public final double maxX() {
      return minX() + width();
   }

   public final double maxY() {
      return minY() + height();
   }

   public final double midX() {
      return minX() + width() / 2;
   }

   public final double midY() {
      return minY() + height() / 2;
   }

   public final double width() {
      return _size.width();
   }

   public final double height() {
      return _size.height();
   }

   public final PageSize size() {
      return _size;
   }

   public final boolean contains(final PagePoint point) {
      return point.x() >= minX() && point.x() < maxX() && point.y() >= minY() && point.y() < maxY();
   }

   public final boolean meets(final PageRect other) {
      return minX() < other.maxX() && other.minX() < maxX() && minY() < other.maxY() && other.minY() < maxY();
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof PageRect)) {
         return false;
      }
      final PageRect other = (PageRect) object;
      return _corner.equals(other._corner) && _size.equals(other._size);
   }

   @Override
   public int hashCode() {
      int hash = Objects.hashCode(_corner);
      hash = 31 * hash + Objects.hashCode(_size);
      return hash;
   }

   public void dispose() {
   }

}
