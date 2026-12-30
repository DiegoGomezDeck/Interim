package com.consultar.interim.host.screen;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.panels.PageSize;
import com.consultar.interim.shared.SharedMath;

public abstract class ScreenScaling {

   protected static double centringMargin(double room, double length, double pixelsPerPoint) {
      return Math.floor((room - length) / 2 * pixelsPerPoint + GlobalMembersScreenScaling.WHOLE_PIXEL_TOLERANCE) / pixelsPerPoint;
   }

   public void dispose() {
   }

   public abstract double pointsPerAltoPoint(double fitting, double pixelsPerPoint);

   public abstract PageRect screenViewFrame(final PageRect page, final PageRect free, final PageSize alto, double pixelsPerPoint);

   public final boolean isSmooth(double fitting, double pixelsPerPoint) {
      final double pixels = pointsPerAltoPoint(fitting, pixelsPerPoint) * pixelsPerPoint;
      return Math.abs(pixels - SharedMath.round(pixels)) > GlobalMembersScreenScaling.WHOLE_PIXEL_TOLERANCE;
   }

   public final PageRect screenIn(final PageRect page, final PageRect free, final PageSize alto, double pixelsPerPoint) {
      return screenInView(screenViewFrame(page, free, alto, pixelsPerPoint), alto, pixelsPerPoint);
   }

   public final PageRect screenInView(final PageRect view, final PageSize alto, double pixelsPerPoint) {
      final double fitting = Math.min(view.width() / alto.width(), view.height() / alto.height());
      final double points  = pointsPerAltoPoint(fitting, pixelsPerPoint);
      final double width   = alto.width() * points;
      final double height  = alto.height() * points;
      final double left    = ScreenScaling.centringMargin(view.width(), width, pixelsPerPoint);
      final double top     = ScreenScaling.centringMargin(view.height(), height, pixelsPerPoint);
      return new PageRect(view.minX() + left, view.minY() + top, width, height);
   }

}
