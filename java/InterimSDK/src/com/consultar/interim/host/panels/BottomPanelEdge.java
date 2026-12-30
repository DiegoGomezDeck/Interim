package com.consultar.interim.host.panels;

public class BottomPanelEdge extends PanelEdge {

   @Override
   public PageRect stripOf(final PageRect rect, double thickness) {
      return new PageRect(rect.minX(), rect.maxY() - thickness, rect.width(), thickness);
   }

   @Override
   public PageRect stripBeyond(final PageRect rect, double thickness) {
      return new PageRect(rect.minX(), rect.maxY(), rect.width(), thickness);
   }

   @Override
   public PageRect remainderOf(final PageRect rect, double thickness) {
      return new PageRect(rect.minX(), rect.minY(), rect.width(), rect.height() - thickness);
   }

   @Override
   public PageRect gripOf(final PageRect panel, double thickness) {
      return new PageRect(panel.minX(), panel.minY(), panel.width(), thickness);
   }

   @Override
   public PageRect contentOf(final PageRect panel, double thickness) {
      return new PageRect(panel.minX(), panel.minY() + thickness, panel.width(), panel.height() - thickness);
   }

   @Override
   public double outwardOf(final PagePoint move) {
      return move.y();
   }

   @Override
   public double alongOf(final PagePoint move) {
      return Math.abs(move.x());
   }

   @Override
   public double distanceInside(final PageRect page, final PagePoint point) {
      return page.maxY() - point.y();
   }

}
