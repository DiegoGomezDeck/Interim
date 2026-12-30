package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.screen.AntialiasedScaling;
import com.consultar.interim.host.screen.ScreenScaling;
import com.consultar.interim.shared.SharedConversions;
import java.util.List;
import java.util.TreeMap;

public class FocusArrangement extends RoomArrangement {

   private static final double LEAST_THUMBNAIL_HEIGHT = 100;
   private static final double LEAST_THUMBNAIL_SHARE  = 0.25;
   private static final int    HALVINGS               = 60;

   private final AltoPage      _page;
   private final int           _machines;
   private final int           _focused;
   private final ScreenScaling _scaling;

   private double largestZoom(final TitlePlace titles) {
      return Math.max(0.0, new ScreenRows(1, 1).zoomIn(_page, titles, RowLanes.none()));
   }

   private double largestZoomWithThumbnails(final TitlePlace titles) {
      double tooLarge = largestZoom(titles);
      if (leavesRoomForTheThumbnails(tooLarge, titles)) {
         return tooLarge;
      }
      double fitting = 0;
      for (int halving = 0; halving < FocusArrangement.HALVINGS; halving++) {
         final double middle = (fitting + tooLarge) / 2;
         if (leavesRoomForTheThumbnails(middle, titles)) {
            fitting = middle;
         }
         else {
            tooLarge = middle;
         }
      }
      return fitting;
   }

   private boolean leavesRoomForTheThumbnails(double zoom, final TitlePlace titles) {
      if (_machines == 1) {
         return true;
      }
      final ThumbnailRows thumbnails = ThumbnailRows.largest(_page, zoom, titles, _machines - 1);
      return thumbnails != null && thumbnails.zoom() >= Math.min(FocusArrangement.LEAST_THUMBNAIL_HEIGHT / _page.alto().height(),
                                                                 zoom * FocusArrangement.LEAST_THUMBNAIL_SHARE);
   }

   private int machineOfThumbnail(int thumbnail) {
      return thumbnail < _focused ? thumbnail : thumbnail + 1;
   }

   @Override
   protected ScreenPlacement placedWith(final TitlePlace titles) {
      final double        zoom       = _page.zoomFor(_scaling, largestZoomWithThumbnails(titles));
      final ThumbnailRows thumbnails = ThumbnailRows.largest(_page, zoom, titles, _machines - 1);
      if (thumbnails == null) {
         return new ScreenPlacement(_focused, new TitledScreen(_page.centredWithTitle(zoom, titles), titles), zoom);
      }
      final double                   thumbnailZoom = _page.zoomFor(new AntialiasedScaling(), Math.min(thumbnails.zoom(), zoom));
      final List<PageRect>           places        = thumbnails.frames(thumbnailZoom);
      TreeMap<Integer, TitledScreen> screens       = new TreeMap<>();
      screens.putIfAbsent(_focused, new TitledScreen(thumbnails.focusedFrame(thumbnailZoom), titles));
      for (int thumbnail = 0; thumbnail < _machines - 1; thumbnail++) {
         screens.putIfAbsent(machineOfThumbnail(thumbnail), new TitledScreen(places.get(SharedConversions.toIndex(thumbnail)), thumbnails.titles()));
      }
      return new ScreenPlacement(screens, zoom);
   }

   public FocusArrangement(final AltoPage page, int machines, int focused, final ScreenScaling scaling) {
      super(page.titleBars());
      _page     = page;
      _machines = machines;
      _focused  = focused;
      _scaling  = scaling;
   }

}
