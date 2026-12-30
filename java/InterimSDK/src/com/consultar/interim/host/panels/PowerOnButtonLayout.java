package com.consultar.interim.host.panels;

public class PowerOnButtonLayout {

   private static final double WIDTH  = 120;
   private static final double HEIGHT = 44;

   public static PageRect frameIn(final PageRect screen) {
      final double width  = Math.min(PowerOnButtonLayout.WIDTH, screen.width());
      final double height = Math.min(PowerOnButtonLayout.HEIGHT, screen.height());
      return new PageRect(screen.midX() - width / 2, screen.midY() - height / 2, width, height);
   }

   public void dispose() {
   }

}
