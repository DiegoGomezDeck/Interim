package com.consultar.interim.host.panels;

public class PageAboveKeyboard {

   private static final double SMALLEST_SHARE_OF_PAGE = 0.4;
   private static final double SMALLEST_HEIGHT        = 250;

   public static PageRect of(final PageRect page, final PageRect free) {
      if (free.height() >= Math.max(PageAboveKeyboard.SMALLEST_HEIGHT, page.height() * PageAboveKeyboard.SMALLEST_SHARE_OF_PAGE)) {
         return free;
      }
      return new PageRect(free.minX(), page.minY(), free.width(), page.height());
   }

   public void dispose() {
   }

}
