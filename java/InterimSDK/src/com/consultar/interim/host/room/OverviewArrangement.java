package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.screen.ScreenScaling;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;
import java.util.TreeMap;

public class OverviewArrangement extends RoomArrangement {

   private static final double LEAST_GROWTH_FOR_OTHER_ROWS = 1.1;

   private final AltoPage             _page;
   private final ArrayList<AltoGroup> _groups;
   private final RowLanes             _lanes;
   private final ScreenScaling        _scaling;

   private static List<AltoGroup> equalGroups(int machines, final AltoGroup group) {
      ArrayList<AltoGroup> groups = new ArrayList<>();
      for (int machine = 0; machine < machines; machine++) {
         groups.add(group);
      }
      return groups;
   }

   private GroupRows largestRows(final TitlePlace titles) {
      final List<GroupRows> candidates = GroupRows.of(_groups);
      int                   largest    = 0;
      for (int index = 1; index < candidates.size(); index++) {
         if (candidates.get(index).zoomIn(_page, titles, _lanes) > candidates.get(largest).zoomIn(_page, titles, _lanes)) {
            largest = index;
         }
      }
      return candidates.get(largest);
   }

   @Override
   protected ScreenPlacement placedWith(final TitlePlace titles) {
      final GroupRows                rows    = largestRows(titles);
      final double                   zoom    = _page.zoomFor(_scaling, rows.zoomIn(_page, titles, _lanes));
      TreeMap<Integer, TitledScreen> screens = new TreeMap<>();
      int                            machine = 0;
      for (final PageRect group : rows.spreadIn(_page, zoom, titles, _lanes)) {
         final AltoGroup asked   = _groups.get(SharedConversions.toIndex(machine));
         final double    left    = asked.leftOfTheAltoIn(group, zoom);
         final PageRect  alto    = _page.placed(left, group.minY(), zoom);
         final boolean   isAlone = !asked.isLargerThan(_page.alto()) && !asked.spreads();
         screens.putIfAbsent(machine++,
                             new TitledScreen(
                                   AltoFrames.ofTheScreen(alto)
                                         .withGroup(isAlone ? alto
                                               : new PageRect(alto.minX() - (left - group.minX()), alto.minY(), group.width(), group.height())),
                                   titles));
      }
      return new ScreenPlacement(screens, zoom);
   }

   @Override
   protected boolean isWorthTurning(final ScreenPlacement above, final ScreenPlacement turned) {
      final boolean keepsTheRows = largestRows(_page.titleBars().above()).rows() == largestRows(_page.titleBars().turned()).rows();
      return keepsTheRows ? turned.isLargerThan(above) : turned.zoom() >= OverviewArrangement.LEAST_GROWTH_FOR_OTHER_ROWS * above.zoom();
   }

   public OverviewArrangement(final AltoPage page, int machines) {
      this(page, machines, RowLanes.none());
   }

   public OverviewArrangement(final AltoPage page, int machines, final RowLanes lanes) {
      this(page, OverviewArrangement.equalGroups(machines, AltoGroup.of(page.alto())), lanes, GlobalMembersOverviewArrangement.FILLING);
   }

   public OverviewArrangement(final AltoPage page, final List<AltoGroup> groups, final RowLanes lanes, final ScreenScaling scaling) {
      super(page.titleBars());
      _page    = page;
      _groups  = new ArrayList<>(groups);
      _lanes   = lanes;
      _scaling = scaling;
   }

}
