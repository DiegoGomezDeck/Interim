package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;

public abstract class RoomArrangement {

   private final TitleBars _titleBars;

   protected RoomArrangement(final TitleBars titleBars) {
      _titleBars = titleBars;
   }

   protected static TitledScreen screenIn(final AltoPage page, final PageRect place, final AltoGroup group, double zoom, final TitlePlace titles) {
      final double   left    = group.leftOfTheAltoIn(place, zoom);
      final PageRect alto    = page.placed(left, place.minY(), zoom);
      final boolean  isAlone = !group.isLargerThan(page.alto()) && !group.spreads();
      return new TitledScreen(AltoFrames.ofTheScreen(alto)
            .withGroup(isAlone ? alto : new PageRect(alto.minX() - (left - place.minX()), alto.minY(), place.width(), place.height())), titles);
   }

   protected abstract ScreenPlacement placedWith(final TitlePlace titles);

   protected boolean isWorthTurning(final ScreenPlacement above, final ScreenPlacement turned) {
      return turned.isLargerThan(above);
   }

   public void dispose() {
   }

   public ScreenPlacement placement() {
      final ScreenPlacement above  = placedWith(_titleBars.above());
      final ScreenPlacement turned = placedWith(_titleBars.turned());
      return isWorthTurning(above, turned) ? turned : above;
   }

}
