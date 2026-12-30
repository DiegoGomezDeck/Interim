package com.consultar.interim.javadesktop;

import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.room.*;

public class RoomSizes_JavaDesktop {

   private static final double ALTO_WIDTH  = 606;
   private static final double ALTO_HEIGHT = 808;
   private static final double STEP        = 2;
   private static final int    ONE_ALTO    = 1;
   private static final int    ONLY        = 0;
   private static final double WHOLE       = 1;

   public static PageSize toOpen(final RoomStage stage, final PageSize available) {
      if (stage.placement().screens().size() > ONE_ALTO) {
         return available;
      }
      for (double width = ALTO_WIDTH; width <= available.width(); width += STEP) {
         for (double height = ALTO_HEIGHT; height <= available.height(); height += STEP) {
            if (showsAtOnePixelAPointUnderItsTitle(stage, width, height)) {
               return new PageSize(width, height);
            }
         }
      }
      return available;
   }

   private static boolean showsAtOnePixelAPointUnderItsTitle(final RoomStage stage, final double width, final double height) {
      final PageRect page = new PageRect(0, 0, width, height);
      stage.resize(page, page, WHOLE);
      return (stage.placement().zoom() >= WHOLE) && !stage.placement().hasTurnedTitle(ONLY);
   }

}
