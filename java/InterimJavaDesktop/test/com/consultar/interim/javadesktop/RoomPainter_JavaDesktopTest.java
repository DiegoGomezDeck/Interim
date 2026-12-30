package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.room.*;

class RoomPainter_JavaDesktopTest {

   private static final int                     INK     = 0x121417;
   private static final int                     PAPER   = 0xFBF9F2;
   private static final int                     PLATE   = 0x3A3F4A;
   private static final RoomPainter_JavaDesktop PAINTER = new RoomPainter_JavaDesktop(List.of("Maxc", "Ivy"));

   private static Painting roomOf(final RoomStage stage) {
      return Painting.onWhite(DrawnRoom.WIDTH, DrawnRoom.HEIGHT, graphics -> PAINTER.paint(graphics, stage));
   }

   private static Painting stickersOf(final RoomStage stage) {
      return Painting.onWhite(DrawnRoom.WIDTH, DrawnRoom.HEIGHT, graphics -> PAINTER.paintStickers(graphics, stage));
   }

   private static int darkestIn(final Painting painting, final PageRect rect) {
      return painting.darkestIn((int) rect.minX(), (int) rect.minY(), (int) rect.width(), (int) rect.height());
   }

   @Test
   void theCableIsPaintedInInkInEveryView() {
      for (final AltoPortrait portrait : AltoPortrait.values()) {
         final RoomStage stage = DrawnRoom.of(portrait, DrawnRoom.BARE, DrawnRoom.BARE);
         final PageRect  cable = stage.schematic().cable().get(0);
         assertEquals(INK, roomOf(stage).colorAt((int) cable.midX(), (int) cable.midY()), portrait.toString());
      }
   }

   @Test
   void theCableHasItsNameOnAPlate() {
      final RoomStage stage = DrawnRoom.of(AltoPortrait.SCREEN, DrawnRoom.BARE, DrawnRoom.BARE);
      final PageRect  name  = stage.schematic().cableName().get(0);
      assertEquals(PLATE, roomOf(stage).colorAt((int) name.minX() + 2, (int) name.midY()));
   }

   @Test
   void theScreenViewShowsTheIconOfEachDevice() {
      final RoomStage          stage   = DrawnRoom.of(AltoPortrait.SCREEN, DrawnRoom.FULL, DrawnRoom.BARE);
      final Painting           room    = roomOf(stage);
      final List<PlacedDevice> devices = stage.schematic().devices();
      assertEquals(5, devices.size());
      for (final PlacedDevice device : devices) {
         final PageRect icon = device.icon();
         assertTrue(room.darkestIn((int) icon.minX() + 6, (int) icon.minY() + 6, 24, 24) < 80, device.device().name());
      }
   }

   @Test
   void theDrawnAltosHaveTheirCreamMonitors() {
      for (final AltoPortrait portrait : List.of(AltoPortrait.WITH_KEYBOARD, AltoPortrait.WHOLE)) {
         final RoomStage stage   = DrawnRoom.of(portrait, DrawnRoom.FULL, DrawnRoom.BARE);
         final PageRect  monitor = stage.placement().framesOf(1).monitor();
         assertEquals(0xEFE6CF, roomOf(stage).colorAt((int) (monitor.minX() + (monitor.width() * 0.04)), (int) monitor.midY()), portrait.toString());
      }
   }

   @Test
   void everyDrawnDeviceHasItsNameOnAPlate() {
      final RoomStage stage = DrawnRoom.of(AltoPortrait.WHOLE, DrawnRoom.FULL);
      final Painting  room  = roomOf(stage);
      assertFalse(stage.drawnDevices().isEmpty());
      for (final DrawnDevice device : stage.drawnDevices()) {
         final PageRect name = device.name();
         assertEquals(PLATE, room.colorAt((int) name.midX(), (int) name.minY() + 1), device.device().name());
      }
   }

   @Test
   void theStickersArePaintedOnTheMonitorsOnlyWhereTheStageAsksForThem() {
      final RoomStage drawn    = DrawnRoom.of(AltoPortrait.WHOLE, DrawnRoom.BARE, DrawnRoom.BARE);
      final Painting  stickers = stickersOf(drawn);
      for (int machine = 0; machine < 2; machine++) {
         final PageRect label = new NameSticker(drawn.placement().framesOf(machine).monitor()).label();
         assertTrue(stickers.widthOf(PAPER, (int) label.minY() + 2) > 0);
         assertTrue(darkestIn(stickers, label) < 80);
      }
      final Painting screens = stickersOf(DrawnRoom.of(AltoPortrait.SCREEN, DrawnRoom.BARE, DrawnRoom.BARE));
      assertEquals(255, screens.darkestIn(0, 0, DrawnRoom.WIDTH, DrawnRoom.HEIGHT));
   }

   @Test
   void anAltoOutOfViewHasNoSticker() {
      final RoomStage stage = DrawnRoom.of(AltoPortrait.WHOLE, DrawnRoom.BARE, DrawnRoom.BARE);
      stage.toggleAlone(1);
      assertFalse(stage.placement().shows(0));
      assertDoesNotThrow(() -> stickersOf(stage));
   }

}
