package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;

public class TitleOnTheMonitor extends TitlePlace {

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
      return TitlePlace.GAP;
   }

   @Override
   public double spaceBeside() {
      return 0;
   }

   @Override
   public double spaceAbove() {
      return 0;
   }

   @Override
   public double leastMarginBeside() {
      return TitlePlace.GAP;
   }

   @Override
   public double leastMarginAbove() {
      return TitlePlace.GAP;
   }

   @Override
   public PageRect titleOf(final PageRect monitor) {
      return new NameSticker(monitor).place();
   }

}
