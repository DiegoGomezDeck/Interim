package com.consultar.interim.host.panels;

public class PanelGround {

   private static final double ROUNDING = 0.01;

   private static double outwards(double side, double safeSide, double pageSide) {
      return Math.abs(side - safeSide) < PanelGround.ROUNDING ? pageSide : side;
   }

   public static PageRect of(final PageRect page, final PageRect safe, final PageRect panel) {
      final double left   = PanelGround.outwards(panel.minX(), safe.minX(), page.minX());
      final double top    = PanelGround.outwards(panel.minY(), safe.minY(), page.minY());
      final double right  = PanelGround.outwards(panel.maxX(), safe.maxX(), page.maxX());
      final double bottom = PanelGround.outwards(panel.maxY(), safe.maxY(), page.maxY());
      return new PageRect(left, top, right - left, bottom - top);
   }

   public void dispose() {
   }

}
