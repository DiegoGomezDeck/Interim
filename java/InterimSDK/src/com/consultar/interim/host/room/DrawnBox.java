package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;

public class DrawnBox {

   private PageRect  _rect;
   private double    _corner;
   private int       _color;
   private double    _edge;
   private BoxShadow _shadow;

   private DrawnBox(final PageRect rect, double corner, int color, double edge, final BoxShadow shadow) {
      _rect   = rect;
      _corner = corner;
      _color  = color;
      _edge   = edge;
      _shadow = shadow;
   }

   public DrawnBox(final PageRect rect, double corner, int color, double edge) {
      this(rect, corner, color, edge, BoxShadow.none());
   }

   public static DrawnBox shadowOf(final PageRect rect, double corner, final BoxShadow shadow) {
      return new DrawnBox(rect, corner, GlobalMembersDrawnBox.BLACK, 0, shadow);
   }

   public final DrawnBox placedIn(final PageRect rect, double scale) {
      return new DrawnBox(rect, _corner * scale, _color, _edge, _shadow.scaledBy(scale));
   }

   public final PageRect rect() {
      return _rect;
   }

   public final double corner() {
      return _corner;
   }

   public final int color() {
      return _color;
   }

   public final double edge() {
      return _edge;
   }

   public final boolean isAShadow() {
      return !_shadow.isNone();
   }

   public final BoxShadow shadow() {
      return _shadow;
   }

   public void dispose() {
   }

}
