package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;

public class HiddenTitle extends TitlePlace {

   private final TitlePlace _title;

   public HiddenTitle(final TitlePlace title) {
      super();
      _title = title;
   }

   @Override
   public boolean isTurned() {
      return _title.isTurned();
   }

   @Override
   public double gapBeside() {
      return _title.gapBeside();
   }

   @Override
   public double gapAbove() {
      return _title.gapAbove();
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
      return gapBeside();
   }

   @Override
   public double leastMarginAbove() {
      return gapAbove();
   }

   @Override
   public PageRect titleOf(final PageRect screen) {
      return _title.titleOf(screen);
   }

}
