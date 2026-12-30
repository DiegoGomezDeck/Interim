package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;

public class TitleAbove extends TitlePlace {

   @Override
   public boolean isTurned() {
      return false;
   }

   @Override
   public double gapBeside() {
      return TitlePlace.GAP;
   }

   @Override
   public double gapAbove() {
      return TitlePlace.BAR;
   }

   @Override
   public double spaceBeside() {
      return 0;
   }

   @Override
   public double spaceAbove() {
      return TitlePlace.BAR;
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
      return new PageRect(screen.minX(), screen.minY() - TitlePlace.BAR, TitlePlace.lengthOn(screen), TitlePlace.BAR);
   }

}
