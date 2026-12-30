package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.screen.AntialiasedScaling;

public class AloneArrangement extends RoomArrangement {

   private final AltoPage _page;
   private final int      _machine;

   private ScreenPlacement placed(double fitting, final TitlePlace titles) {
      final double zoom = _page.zoomFor(new AntialiasedScaling(), fitting);
      return new ScreenPlacement(_machine, new TitledScreen(_page.centredWithTitle(zoom, titles), titles), zoom);
   }

   @Override
   protected ScreenPlacement placedWith(final TitlePlace titles) {
      return placed(new ScreenRows(1, 1).zoomIn(_page, titles, RowLanes.none()), titles);
   }

   public AloneArrangement(final AltoPage page, int machine) {
      super(page.titleBars());
      _page    = page;
      _machine = machine;
   }

   @Override
   public ScreenPlacement placement() {
      final double     fitting = Math.min(_page.rect().width() / _page.alto().width(), _page.rect().height() / _page.alto().height());
      final PageRect   frame   = _page.centred(_page.zoomFor(new AntialiasedScaling(), fitting));
      final double     beside  = frame.minX() - _page.rect().minX();
      final double     above   = frame.minY() - _page.rect().minY();
      final TitlePlace titles  = beside >= above ? _page.titleBars().turned() : _page.titleBars().above();
      if (titles.fitsBeside(frame, _page.rect())) {
         return placed(fitting, titles);
      }
      return super.placement();
   }

}
