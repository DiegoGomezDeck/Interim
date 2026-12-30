package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PagePoint;
import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.panels.PageSize;
import com.consultar.interim.host.screen.ScreenScaling;
import com.consultar.interim.shared.SharedMath;

public class AltoPage {

   private PageRect  _rect;
   private PageSize  _alto;
   private double    _pixelsPerPoint;
   private TitleBars _titleBars;

   private AltoPage(final PageRect rect, final PageSize alto, double pixelsPerPoint, final TitleBars titleBars) {
      _rect           = rect;
      _alto           = alto;
      _pixelsPerPoint = pixelsPerPoint;
      _titleBars      = titleBars;
   }

   private double onWholePixel(double place) {
      return SharedMath.round(place * _pixelsPerPoint) / _pixelsPerPoint;
   }

   public AltoPage(final PageRect rect, final PageSize alto, double pixelsPerPoint) {
      this(rect, alto, pixelsPerPoint, TitleBars.shown());
   }

   public final PageRect rect() {
      return _rect;
   }

   public final PageSize alto() {
      return _alto;
   }

   public final TitleBars titleBars() {
      return _titleBars;
   }

   public final AltoPage withTitleBars(final TitleBars titleBars) {
      return new AltoPage(_rect, _alto, _pixelsPerPoint, titleBars);
   }

   public final AltoPage withAlto(final PageSize alto) {
      return new AltoPage(_rect, alto, _pixelsPerPoint, _titleBars);
   }

   public final AltoPage withRect(final PageRect rect) {
      return new AltoPage(rect, _alto, _pixelsPerPoint, _titleBars);
   }

   public final double zoomFor(final ScreenScaling scaling, double fitting) {
      return scaling.pointsPerAltoPoint(Math.max(0.0, fitting), _pixelsPerPoint);
   }

   public final boolean hasWholePixelsAt(double zoom) {
      final double pixels = zoom * _pixelsPerPoint;
      return SharedMath.round(pixels) >= 1 && Math.abs(pixels - SharedMath.round(pixels)) < GlobalMembersAltoPage.ROUNDING;
   }

   public final PageSize screenAt(double zoom) {
      return new PageSize(_alto.width() * zoom, _alto.height() * zoom);
   }

   public final PageRect placed(double x, double y, double zoom) {
      return new PageRect(new PagePoint(onWholePixel(x), onWholePixel(y)), screenAt(zoom));
   }

   public final PageRect centred(double zoom) {
      final PageSize screen = screenAt(zoom);
      return placed(_rect.midX() - screen.width() / 2, _rect.midY() - screen.height() / 2, zoom);
   }

   public final PageRect centredWithTitle(double zoom, final TitlePlace title) {
      final PageSize screen = screenAt(zoom);
      return placed(_rect.midX() + (title.spaceBeside() - screen.width()) / 2, _rect.midY() + (title.spaceAbove() - screen.height()) / 2, zoom);
   }

   public void dispose() {
   }

}
