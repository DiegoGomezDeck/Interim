package com.consultar.interim.host.panels;

public class EdgeSwipe {

   private static final double EDGE_ZONE      = 44;
   private static final double SHORTEST_SWIPE = 48;

   private final PagePoint _start;
   private final PagePoint _move;

   private boolean goesOut(Edge edge) {
      return goesFarEnough(edge, PanelEdge.of(edge).outwardOf(_move));
   }

   private boolean goesIn(Edge edge) {
      return goesFarEnough(edge, -PanelEdge.of(edge).outwardOf(_move));
   }

   private boolean goesFarEnough(Edge edge, double across) {
      return across >= EdgeSwipe.SHORTEST_SWIPE && across > PanelEdge.of(edge).alongOf(_move);
   }

   private boolean showsPanelOf(Edge edge, final EdgePanels panels, final PageRect page) {
      final boolean startsAtTheEdge = PanelEdge.of(edge).distanceInside(page, _start) <= EdgeSwipe.EDGE_ZONE;
      return panels.has(edge) && !panels.isOpen(edge) && startsAtTheEdge && goesIn(edge);
   }

   private boolean hidesPanelOf(Edge edge, final EdgePanels panels, final PageRect page) {
      return panels.isOpen(edge) && panels.frameIn(edge, page).contains(_start) && goesOut(panels.sideOf(edge));
   }

   public EdgeSwipe(final PagePoint start, final PagePoint move) {
      _start = start;
      _move  = move;
   }

   public final PanelChange changeOf(final EdgePanels panels, final PageRect page) {
      if (panels.holdsAny()) {
         return PanelChange.none();
      }
      for (final Edge edge : GlobalMembersEdgeSwipe.EDGES) {
         if (showsPanelOf(edge, panels, page)) {
            return PanelChange.show(edge);
         }
         if (hidesPanelOf(edge, panels, page)) {
            return PanelChange.hide(edge);
         }
      }
      return PanelChange.none();
   }

   public void dispose() {
   }

}
