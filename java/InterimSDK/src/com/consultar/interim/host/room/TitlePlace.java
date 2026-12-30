package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;

public abstract class TitlePlace {

   protected static final double BAR = 38;
   protected static final double GAP = 8;

   protected static double lengthOn(final PageRect screen) {
      return Math.min(screen.width(), screen.height());
   }

   public void dispose() {
   }

   public abstract boolean isTurned();

   public abstract double gapBeside();

   public abstract double gapAbove();

   public abstract double spaceBeside();

   public abstract double spaceAbove();

   public abstract double leastMarginBeside();

   public abstract double leastMarginAbove();

   public abstract PageRect titleOf(final PageRect screen);

   public final boolean fitsBeside(final PageRect screen, final PageRect page) {
      final PageRect title = titleOf(screen);
      return title.minX() >= page.minX() && title.minY() >= page.minY();
   }

}
