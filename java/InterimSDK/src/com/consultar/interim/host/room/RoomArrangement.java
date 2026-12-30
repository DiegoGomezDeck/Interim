package com.consultar.interim.host.room;

public abstract class RoomArrangement {

   private final TitleBars _titleBars;

   protected RoomArrangement(final TitleBars titleBars) {
      _titleBars = titleBars;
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
