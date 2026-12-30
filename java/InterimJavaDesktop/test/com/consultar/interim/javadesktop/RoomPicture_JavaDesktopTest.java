package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.image.*;
import java.io.*;
import java.nio.file.*;
import java.util.*;
import java.util.List;
import javax.imageio.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.shared.*;

class RoomPicture_JavaDesktopTest {

   private static final int    INK   = 0x121417;
   private static final int    RED   = 0xFF0000;
   private static final String BLUE  = "#336699";
   private static final int    GRAY  = 0x808080;
   private static final double TWICE = 2;

   private final RoomStage               stage   = DrawnRoom.of(AltoPortrait.SCREEN, DrawnRoom.BARE, DrawnRoom.BARE);
   private final RoomPicture_JavaDesktop picture = new RoomPicture_JavaDesktop(new RoomPainter_JavaDesktop(List.of("Maxc", "Ivy")), new BackgroundPainter_JavaDesktop(Background.none(), "."), stage);

   private Painting paintingAt(final double scale) {
      return Painting.onWhite(DrawnRoom.WIDTH, DrawnRoom.HEIGHT, graphics -> picture.paint(graphics, DrawnRoom.WIDTH, DrawnRoom.HEIGHT, scale));
   }

   @Test
   void itPaintsTheBackgroundAndThenTheRoom() {
      final PageRect cable    = stage.schematic().cable().get(0);
      final Painting painting = paintingAt(1);
      assertEquals(GRAY, painting.colorAt(2, 2));
      assertEquals(INK, painting.colorAt((int) cable.midX(), (int) cable.midY()));
   }

   @Test
   void itKeepsThePaintedRoomUntilItIsToldThatTheStageChanged() {
      paintingAt(1);
      final Object kept = picture.image();
      paintingAt(1);
      assertSame(kept, picture.image());
      picture.stageChanged();
      paintingAt(1);
      assertNotSame(kept, picture.image());
   }

   @Test
   void itPaintsTheRoomAgainAtAnotherSizeOrScale() {
      paintingAt(1);
      final Object once = picture.image();
      paintingAt(TWICE);
      assertNotSame(once, picture.image());
      assertEquals(DrawnRoom.WIDTH * 2, picture.image().getWidth());
      final Object twice = picture.image();
      Painting.onWhite(DrawnRoom.WIDTH, DrawnRoom.HEIGHT, graphics -> picture.paint(graphics, DrawnRoom.WIDTH - 1, DrawnRoom.HEIGHT, TWICE));
      assertNotSame(twice, picture.image());
   }

   @Test
   void atTwiceTheScaleItIsPaintedInTwiceThePixelsAndShownAtTheSameSize() {
      final PageRect cable    = stage.schematic().cable().get(0);
      final Painting painting = paintingAt(TWICE);
      assertEquals(INK, painting.colorAt((int) cable.midX(), (int) cable.midY()));
      assertEquals(INK, picture.image().getRGB((int) (cable.midX() * 2), (int) (cable.midY() * 2)) & 0xFFFFFF);
   }

   @Test
   void anAltoShownAloneHasOnlyTheColorOfTheRoomBehindAndNotItsImage(@TempDir final Path resources) throws IOException {
      final BufferedImage red = new BufferedImage(20, 20, BufferedImage.TYPE_INT_RGB);
      Files.createDirectories(resources.resolve("backgrounds"));
      for (int x = 0; x < red.getWidth(); x++) {
         for (int y = 0; y < red.getHeight(); y++) {
            red.setRGB(x, y, RED);
         }
      }
      ImageIO.write(red, "png", resources.resolve("backgrounds").resolve("red.png").toFile());
      final BackgroundPainter_JavaDesktop background = new BackgroundPainter_JavaDesktop(new Background(BLUE, "backgrounds/red.png", Background.FILL, ""), resources.toString());
      final RoomPicture_JavaDesktop       room       = new RoomPicture_JavaDesktop(new RoomPainter_JavaDesktop(List.of("Maxc", "Ivy")), background, stage);
      assertEquals(RED, Painting.onWhite(DrawnRoom.WIDTH, DrawnRoom.HEIGHT, graphics -> room.paint(graphics, DrawnRoom.WIDTH, DrawnRoom.HEIGHT, 1)).colorAt(2, 2));
      stage.toggleAlone(0);
      room.stageChanged();
      assertEquals(0x336699, Painting.onWhite(DrawnRoom.WIDTH, DrawnRoom.HEIGHT, graphics -> room.paint(graphics, DrawnRoom.WIDTH, DrawnRoom.HEIGHT, 1)).colorAt(2, 2));
   }

}
