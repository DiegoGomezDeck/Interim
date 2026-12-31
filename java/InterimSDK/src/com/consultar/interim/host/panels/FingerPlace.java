package com.consultar.interim.host.panels;

public class FingerPlace {

   private static final double FINGER = 44;

   public static PageRect around(final PageRect rect) {
      final double width  = Math.max(FingerPlace.FINGER, rect.width());
      final double height = Math.max(FingerPlace.FINGER, rect.height());
      return new PageRect(rect.midX() - width / 2, rect.midY() - height / 2, width, height);
   }

   public void dispose() {
   }

}
