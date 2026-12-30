package com.consultar.interim.host.panels;

public class PageOverHomeIndicator {

   public static PageRect of(final PageRect bounds, final PageRect safe, final PageRect free) {
      final boolean reachesTheBottom = free.maxY() == safe.maxY();
      if (!reachesTheBottom) {
         return free;
      }
      return new PageRect(free.minX(), free.minY(), free.width(), bounds.maxY() - free.minY());
   }

   public void dispose() {
   }

}
