package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.*;
import java.awt.image.*;
import java.io.*;
import java.nio.file.*;
import javax.imageio.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.shared.*;

class BackgroundPainter_JavaDesktopTest {

   private static final int WIDTH  = 200;
   private static final int HEIGHT = 100;
   private static final int RED    = 0xFF0000;
   private static final int BLUE   = 0x0000FF;
   private static final int GRAY   = 0x808080;

   @TempDir
   Path resources;

   private void writeImage() throws IOException {
      final BufferedImage image    = new BufferedImage(20, 20, BufferedImage.TYPE_INT_RGB);
      final Graphics2D    graphics = image.createGraphics();
      graphics.setColor(new Color(RED));
      graphics.fillRect(0, 0, 10, 20);
      graphics.setColor(new Color(BLUE));
      graphics.fillRect(10, 0, 10, 20);
      graphics.dispose();
      Files.createDirectories(resources.resolve("backgrounds"));
      ImageIO.write(image, "png", resources.resolve("backgrounds").resolve("halves.png").toFile());
   }

   private Painting paintingOf(final Background background) {
      final BackgroundPainter_JavaDesktop painter = new BackgroundPainter_JavaDesktop(background, resources.toString());
      return Painting.onWhite(WIDTH, HEIGHT, graphics -> painter.paint(graphics, WIDTH, HEIGHT));
   }

   private Painting paintingWithTheImage(final String fit) throws IOException {
      writeImage();
      return paintingOf(new Background("", "backgrounds/halves.png", fit, ""));
   }

   @Test
   void aRoomWithNoBackgroundIsGrayAsOnTheWeb() {
      assertEquals(GRAY, paintingOf(Background.none()).colorAt(WIDTH / 2, HEIGHT / 2));
   }

   @Test
   void aRoomWithAColorIsPaintedInThatColor() {
      assertEquals(0x336699, paintingOf(new Background("#336699")).colorAt(5, 5));
   }

   @Test
   void anImageThatFillsCoversTheWholeRoomFromItsMiddle() throws IOException {
      final Painting painting = paintingWithTheImage(Background.FILL);
      assertEquals(RED, painting.colorAt(1, 1));
      assertEquals(BLUE, painting.colorAt(WIDTH - 2, HEIGHT - 2));
   }

   @Test
   void anImageThatFitsShowsAllOfItInTheMiddleOnItsColor() throws IOException {
      final Painting painting = paintingWithTheImage(Background.FIT);
      assertEquals(0x000000, painting.colorAt(10, HEIGHT / 2));
      assertEquals(RED, painting.colorAt((WIDTH / 2) - 10, HEIGHT / 2));
      assertEquals(BLUE, painting.colorAt((WIDTH / 2) + 10, HEIGHT / 2));
   }

   @Test
   void anImageThatTilesRepeatsAtItsOwnSizeFromTheCorner() throws IOException {
      final Painting painting = paintingWithTheImage(Background.TILE);
      assertEquals(RED, painting.colorAt(25, 5));
      assertEquals(BLUE, painting.colorAt(35, 45));
   }

   @Test
   void anImageThatIsNotThereLeavesTheColor() {
      assertEquals(0x000000, paintingOf(new Background("", "backgrounds/gone.png", Background.FILL, "")).colorAt(5, 5));
   }

   @Test
   void behindAnAltoShownAloneOnlyTheColorOfTheRoomIsPaintedAsTheBackdropOfTheWeb() throws IOException {
      writeImage();
      final BackgroundPainter_JavaDesktop painter = new BackgroundPainter_JavaDesktop(new Background("#336699", "backgrounds/halves.png", Background.FILL, ""), resources.toString());
      assertEquals(0x336699, Painting.onWhite(WIDTH, HEIGHT, graphics -> painter.paintColor(graphics, WIDTH, HEIGHT)).colorAt(5, 5));
   }

}
