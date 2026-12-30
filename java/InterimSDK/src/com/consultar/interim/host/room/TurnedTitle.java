package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;

public class TurnedTitle extends TitlePlace {

   @Override
   public boolean isTurned() {
      return true;
   }

   @Override
   public double gapBeside() {
      return TitlePlace.BAR;
   }

   @Override
   public double gapAbove() {
      return TitlePlace.GAP;
   }

   @Override
   public double spaceBeside() {
      return TitlePlace.BAR;
   }

   @Override
   public double spaceAbove() {
      return 0;
   }

   @Override
   public double leastMarginBeside() {
      return 0;
   }

   @Override
   public double leastMarginAbove() {
      return 0;
   }

   @Override
   public PageRect titleOf(final PageRect screen) {
      return new PageRect(screen.minX() - TitlePlace.BAR, screen.minY(), TitlePlace.BAR, TitlePlace.lengthOn(screen));
   }

}
