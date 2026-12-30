package com.consultar.interim.host.screen;

import com.consultar.interim.host.panels.PagePoint;
import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.panels.PageSize;
import com.consultar.interim.shared.SharedMath;

public class PixelPerfectScaling extends ScreenScaling {

   @Override
   public double pointsPerAltoPoint(double fitting, double pixelsPerPoint) {
      final double wholePixels = Math.floor(fitting * pixelsPerPoint);
      if (wholePixels < 1) {
         return fitting;
      }
      return wholePixels / pixelsPerPoint;
   }

   @Override
   public PageRect screenViewFrame(final PageRect page, final PageRect free, final PageSize alto, double pixelsPerPoint) {
      final double fitting        = Math.min(page.width() / alto.width(), page.height() / alto.height());
      final double points         = pointsPerAltoPoint(fitting, pixelsPerPoint);
      final double halfWidth      = alto.width() * points / 2;
      final double height         = alto.height() * points;
      final double middleX        = Math.max(page.minX() + halfWidth, Math.min(free.midX(), page.maxX() - halfWidth));
      final double centred        = Math.max(free.minY(), free.midY() - height / 2);
      final double top            = Math.max(page.minY(), Math.min(centred, page.maxY() - height));
      final double wholePixelLeft = SharedMath.round((middleX - page.width() / 2) * pixelsPerPoint) / pixelsPerPoint;
      final double wholePixelTop  = SharedMath.round(top * pixelsPerPoint) / pixelsPerPoint;
      final double margin         = ScreenScaling.centringMargin(page.height(), height, pixelsPerPoint);
      return new PageRect(new PagePoint(wholePixelLeft, wholePixelTop - margin), page.size());
   }

}
