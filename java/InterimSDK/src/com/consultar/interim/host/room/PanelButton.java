package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;

public class PanelButton {

   private static final double SIZE   = 44;
   private static final double MARGIN = 12;

   private final PageRect _page;

   public PanelButton(final PageRect page) {
      _page = page;
   }

   public final PageRect frame() {
      return new PageRect(_page.maxX() - PanelButton.MARGIN - PanelButton.SIZE, _page.maxY() - PanelButton.MARGIN - PanelButton.SIZE,
            PanelButton.SIZE, PanelButton.SIZE);
   }

   public final PageRect pageAbove() {
      return new PageRect(_page.minX(), _page.minY(), _page.width(), frame().minY() - _page.minY());
   }

   public final PageRect pageBeside() {
      return new PageRect(_page.minX(), _page.minY(), frame().minX() - _page.minX(), _page.height());
   }

   public void dispose() {
   }

}
