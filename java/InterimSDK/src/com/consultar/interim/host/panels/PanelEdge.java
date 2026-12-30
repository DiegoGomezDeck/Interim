package com.consultar.interim.host.panels;

public abstract class PanelEdge {

   public static PanelEdge of(Edge edge) {
      switch (edge) {
         case BOTTOM:
            return GlobalMembersPanelEdge.BOTTOM;
         case LEFT:
            return GlobalMembersPanelEdge.LEFT;
         case RIGHT:
            return GlobalMembersPanelEdge.RIGHT;
      }
      return GlobalMembersPanelEdge.BOTTOM;
   }

   public void dispose() {
   }

   public abstract PageRect stripOf(final PageRect rect, double thickness);

   public abstract PageRect stripBeyond(final PageRect rect, double thickness);

   public abstract PageRect remainderOf(final PageRect rect, double thickness);

   public abstract PageRect gripOf(final PageRect panel, double thickness);

   public abstract PageRect contentOf(final PageRect panel, double thickness);

   public abstract double outwardOf(final PagePoint move);

   public abstract double alongOf(final PagePoint move);

   public abstract double distanceInside(final PageRect page, final PagePoint point);

}
