package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.*;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.room.*;

class RoomSizes_JavaDesktopTest {

   private static final PageSize ALTO      = new PageSize(606, 808);
   private static final PageSize AVAILABLE = new PageSize(1800, 1100);

   private static RoomStage stageOf(final int machines) {
      return new RoomStage(new MachineFocusSpy(), machines, ALTO);
   }

   @Test
   void aRoomOfOneAltoOpensJustLargeEnoughForItsScreenAtOnePixelAPointUnderItsTitleBar() {
      final RoomStage stage = stageOf(1);
      final PageSize  size  = RoomSizes_JavaDesktop.toOpen(stage, AVAILABLE);
      assertEquals(new PageSize(622, 884), size);
      stage.resize(new PageRect(0, 0, size.width(), size.height()), new PageRect(0, 0, size.width(), size.height()), 1);
      assertEquals(1, stage.placement().zoom());
      assertFalse(stage.placement().hasTurnedTitle(0));
   }

   @Test
   void aRoomOfOneAltoOnADisplayTooSmallForItOpensAsLargeAsTheDisplayLets() {
      assertEquals(new PageSize(600, 700), RoomSizes_JavaDesktop.toOpen(stageOf(1), new PageSize(600, 700)));
   }

   @Test
   void aRoomOfSeveralAltosOpensAsLargeAsTheDisplayLets() {
      assertEquals(AVAILABLE, RoomSizes_JavaDesktop.toOpen(stageOf(2), AVAILABLE));
   }

}
