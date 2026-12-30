package com.consultar.interim.host.panels;

public class LeftPanelEdge extends PanelEdge {

   @Override
   public PageRect stripOf(final PageRect rect, double thickness) {
      return new PageRect(rect.minX(), rect.minY(), thickness, rect.height());
   }

   @Override
   public PageRect stripBeyond(final PageRect rect, double thickness) {
      return new PageRect(rect.minX() - thickness, rect.minY(), thickness, rect.height());
   }

   @Override
   public PageRect remainderOf(final PageRect rect, double thickness) {
      return new PageRect(rect.minX() + thickness, rect.minY(), rect.width() - thickness, rect.height());
   }

   @Override
   public PageRect gripOf(final PageRect panel, double thickness) {
      return new PageRect(panel.maxX() - thickness, panel.minY(), thickness, panel.height());
   }

   @Override
   public PageRect contentOf(final PageRect panel, double thickness) {
      return new PageRect(panel.minX(), panel.minY(), panel.width() - thickness, panel.height());
   }

   @Override
   public double outwardOf(final PagePoint move) {
      return -move.x();
   }

   @Override
   public double alongOf(final PagePoint move) {
      return Math.abs(move.y());
   }

   @Override
   public double distanceInside(final PageRect page, final PagePoint point) {
      return point.x() - page.minX();
   }

}
