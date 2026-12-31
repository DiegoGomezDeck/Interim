package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.screen.AntialiasedScaling;
import com.consultar.interim.host.screen.ScreenScaling;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.TreeMap;

public class FocusArrangement extends RoomArrangement {

   private static final double LEAST_THUMBNAIL_HEIGHT = 100;
   private static final double LEAST_THUMBNAIL_SHARE  = 0.25;
   private static final int    HALVINGS               = 30;

   private final AltoPage             _page;
   private final ArrayList<AltoGroup> _groups;
   private final int                  _focused;
   private final RowLanes             _lanes;
   private final ScreenScaling        _scaling;
   private final GroupRows            _focusedRow;
   private final ArrayList<GroupRows> _thumbnailRows;

   private static List<AltoGroup> groupsWithout(int machine, final List<AltoGroup> groups) {
      ArrayList<AltoGroup> others = new ArrayList<>();
      for (int other = 0; other < SharedConversions.toInt(groups.size()); other++) {
         if (other != machine) {
            others.add(groups.get(SharedConversions.toIndex(other)));
         }
      }
      return others;
   }

   private double largestZoom(final TitlePlace titles) {
      return Math.max(0.0, _focusedRow.zoomIn(_page, titles, _lanes));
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
      if (_thumbnailRows.isEmpty()) {
         return true;
      }
      final ThumbnailRows thumbnails = ThumbnailRows.largest(_page, _focusedRow, zoom, titles, _thumbnailRows, _lanes);
      return thumbnails != null && thumbnails.zoom() >= Math.min(FocusArrangement.LEAST_THUMBNAIL_HEIGHT / _page.alto().height(),
                                                                 zoom * FocusArrangement.LEAST_THUMBNAIL_SHARE);
   }

   private int machineOfThumbnail(int thumbnail) {
      return thumbnail < _focused ? thumbnail : thumbnail + 1;
   }

   @Override
   protected ScreenPlacement placedWith(final TitlePlace titles) {
      final double        zoom       = _page.zoomFor(_scaling, largestZoomWithThumbnails(titles));
      final AltoGroup     focused    = _groups.get(SharedConversions.toIndex(_focused));
      final ThumbnailRows thumbnails = ThumbnailRows.largest(_page, _focusedRow, zoom, titles, _thumbnailRows, _lanes);
      if (thumbnails == null) {
         return new ScreenPlacement(_focused,
               RoomArrangement.screenIn(_page, _focusedRow.spreadIn(_page, zoom, titles, _lanes).get(0), focused, zoom, titles), zoom);
      }
      final double                   thumbnailZoom = _page.zoomFor(new AntialiasedScaling(), Math.min(thumbnails.zoom(), zoom));
      TreeMap<Integer, TitledScreen> screens       = new TreeMap<>();
      screens.putIfAbsent(_focused, RoomArrangement.screenIn(_page, thumbnails.focusedGroup(thumbnailZoom), focused, zoom, titles));
      int thumbnail = 0;
      for (final PageRect place : thumbnails.groups(thumbnailZoom)) {
         final int machine = machineOfThumbnail(thumbnail++);
         screens.putIfAbsent(machine, RoomArrangement.screenIn(_page, place, _groups.get(SharedConversions.toIndex(machine)), thumbnailZoom,
                                                               thumbnails.titles()));
      }
      return new ScreenPlacement(screens, zoom);
   }

   public FocusArrangement(final AltoPage page, int machines, int focused, final ScreenScaling scaling) {
      this(page, AltoGroup.equalTo(AltoGroup.of(page.alto()), machines), focused, RowLanes.none(), scaling);
   }

   public FocusArrangement(final AltoPage page, final List<AltoGroup> groups, int focused, final RowLanes lanes, final ScreenScaling scaling) {
      super(page.titleBars());
      _page          = page;
      _groups        = new ArrayList<>(groups);
      _focused       = focused;
      _lanes         = lanes;
      _scaling       = scaling;
      _focusedRow    = GroupRows.evenOf(new ArrayList<>(Arrays.asList(groups.get(SharedConversions.toIndex(focused))))).get(0);
      _thumbnailRows = new ArrayList<>(GroupRows.evenOf(FocusArrangement.groupsWithout(focused, groups)));
   }

}
