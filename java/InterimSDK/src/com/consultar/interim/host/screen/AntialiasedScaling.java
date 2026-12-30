package com.consultar.interim.host.screen;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.panels.PageSize;

public class AntialiasedScaling extends ScreenScaling {

   @Override
   public double pointsPerAltoPoint(double fitting, double pixelsPerPoint) {
      final double pixels      = fitting * pixelsPerPoint;
      final double wholePixels = Math.floor(pixels);
      if (wholePixels >= 1 && pixels < wholePixels * GlobalMembersAntialiasedScaling.WHOLE_PIXELS_REACH) {
         return wholePixels / pixelsPerPoint;
      }
      return fitting;
   }

   @Override
   public PageRect screenViewFrame(final PageRect page, final PageRect free, final PageSize alto, double pixelsPerPoint) {
      return free;
   }

}
