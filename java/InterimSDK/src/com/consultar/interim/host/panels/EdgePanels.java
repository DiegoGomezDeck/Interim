package com.consultar.interim.host.panels;

import java.util.Map;
import java.util.TreeMap;

public class EdgePanels {

   private static final double GAP_BEFORE_KEYS = 4;

   private TreeMap<Edge, Double>  _thickness = new TreeMap<>();
   private TreeMap<Edge, Edge>    _sides     = new TreeMap<>();
   private TreeMap<Edge, Boolean> _open      = new TreeMap<>();
   private TreeMap<Edge, Boolean> _overlays  = new TreeMap<>();
   private TreeMap<Edge, Boolean> _held      = new TreeMap<>();

   private PageRect roomFor(Edge edge, final PageRect page) {
      if (!isOpen(edge) && sideOf(edge) == Edge.BOTTOM) {
         return page;
      }
      PageRect room = page;
      for (final Map.Entry<Edge, Double> belowAndThickness : _thickness.entrySet()) {
         final Edge   below     = belowAndThickness.getKey();
         final double thickness = belowAndThickness.getValue();
         if (below == edge && isOpen(edge)) {
            return room;
         }
         if (isOpen(below) && sideOf(below) == Edge.BOTTOM) {
            room = PanelEdge.of(Edge.BOTTOM).remainderOf(room, thickness);
         }
      }
      return room;
   }

   private boolean takesRoom(Edge edge) {
      return !isOverlay(edge) || (_held.containsKey(edge) && _held.get(edge));
   }

   private double gripOf(Edge edge) {
      return isOverlay(edge) ? EdgePanels.OVERLAY_GRIP : EdgePanels.GRIP;
   }

   private double reachOf(Edge edge) {
      return isOverlay(edge) ? 0 : EdgePanels.GAP_BEFORE_KEYS;
   }

   public static final double GRIP         = 14;
   public static final double OVERLAY_GRIP = 18;

   public final void add(Edge edge, double thickness) {
      _thickness.put(edge, thickness);
   }

   public final void addOverlay(Edge edge, double thickness) {
      add(edge, thickness);
      _overlays.put(edge, true);
   }

   public final void resize(Edge edge, double thickness) {
      if (has(edge)) {
         _thickness.put(edge, thickness);
      }
   }

   public final void lay(Edge edge, Edge side) {
      _sides.put(edge, side);
   }

   public final Edge sideOf(Edge edge) {
      return !_sides.containsKey(edge) ? edge : _sides.get(edge);
   }

   public final boolean has(Edge edge) {
      return _thickness.containsKey(edge);
   }

   public final boolean isOverlay(Edge edge) {
      return _overlays.containsKey(edge);
   }

   public final boolean isOpen(Edge edge) {
      return _open.containsKey(edge);
   }

   public final void open(Edge edge) {
      if (has(edge)) {
         _open.put(edge, true);
      }
   }

   public final void close(Edge edge) {
      _open.remove(edge);
   }

   public final void hold(Edge edge, boolean besideTheRoom) {
      _held.put(edge, besideTheRoom);
   }

   public final void release(Edge edge) {
      _held.remove(edge);
   }

   public final boolean holdsAny() {
      return !_held.isEmpty();
   }

   public final PageRect frameIn(Edge edge, final PageRect page) {
      final PanelEdge panelEdge = PanelEdge.of(sideOf(edge));
      final PageRect  room      = roomFor(edge, page);
      final double    thickness = _thickness.get(edge);
      return isOpen(edge) ? panelEdge.stripOf(room, thickness) : panelEdge.stripBeyond(room, thickness);
   }

   public final PageRect freeIn(final PageRect page) {
      PageRect free = page;
      for (final Map.Entry<Edge, Double> edgeAndThickness : _thickness.entrySet()) {
         final Edge   edge      = edgeAndThickness.getKey();
         final double thickness = edgeAndThickness.getValue();
         if (isOpen(edge) && takesRoom(edge)) {
            free = PanelEdge.of(sideOf(edge)).remainderOf(free, thickness);
         }
      }
      return free;
   }

   public final PageRect uncoveredIn(final PageRect page) {
      PageRect uncovered = page;
      for (final Map.Entry<Edge, Double> edgeAndThickness : _thickness.entrySet()) {
         final Edge   edge      = edgeAndThickness.getKey();
         final double thickness = edgeAndThickness.getValue();
         if (isOpen(edge)) {
            uncovered = PanelEdge.of(sideOf(edge)).remainderOf(uncovered, thickness);
         }
      }
      return uncovered;
   }

   public final PageRect gripIn(Edge edge, final PageRect bounds) {
      return PanelEdge.of(sideOf(edge)).gripOf(bounds, gripOf(edge) + reachOf(edge));
   }

   public final PageRect contentIn(Edge edge, final PageRect bounds) {
      return PanelEdge.of(sideOf(edge)).contentOf(bounds, gripOf(edge));
   }

   public void dispose() {
   }

}
