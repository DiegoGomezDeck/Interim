package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.*;
import java.io.*;
import java.nio.file.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.host.lobby.*;

class LobbyThumbnail_JavaDesktopTest {

   private static final LobbyCardShape SHAPE       = LobbyCardShape.large(240, 100);
   private static final LobbyCardShape WIDER_SHAPE = LobbyCardShape.large(280, 100);

   @TempDir
   Path folder;

   @Test
   void theScreenshotFillsTheWidthOfTheCardFromItsTop() throws IOException {
      final LobbyThumbnail_JavaDesktop thumbnail = new LobbyThumbnail_JavaDesktop(new LobbyResources(folder).installScreenshot("games.png", Color.RED), PictureLoaderFake.AT_ONCE, () -> {
      });
      final Painting                   painting  = Painting.onWhite(300, 400, graphics -> thumbnail.paint(graphics, SHAPE));
      assertEquals(0xFF0000, painting.colorAt(0, 0));
      assertEquals(0xFF0000, painting.colorAt(239, 319));
      assertEquals(Painting.WHITE, painting.colorAt(240, 0));
      assertEquals(Painting.WHITE, painting.colorAt(0, 320));
   }

   @Test
   void aScreenshotThatCannotBeReadPaintsNothing() throws IOException {
      final Path                       broken    = Files.write(folder.resolve("broken.png"), new byte[] { 1, 2, 3 });
      final LobbyThumbnail_JavaDesktop thumbnail = new LobbyThumbnail_JavaDesktop(broken.toString(), PictureLoaderFake.AT_ONCE, () -> {
      });
      assertEquals(Painting.WHITE, Painting.onWhite(300, 400, graphics -> thumbnail.paint(graphics, SHAPE)).colorAt(0, 0));
   }

   private static int colorOf(final LobbyThumbnail_JavaDesktop thumbnail, final LobbyCardShape shape, final int x) {
      return Painting.onWhite(300, 400, graphics -> thumbnail.paint(graphics, shape)).colorAt(x, 0);
   }

   @Test
   void theCardDoesNotWaitForItsScreenshotWhichIsPaintedWhenItArrives() throws IOException {
      final int[]                      arrivals  = { 0 };
      final PictureLoaderFake          loader    = new PictureLoaderFake();
      final LobbyThumbnail_JavaDesktop thumbnail = new LobbyThumbnail_JavaDesktop(new LobbyResources(folder).installScreenshot("games.png", Color.RED), loader, () -> arrivals[0]++);
      assertEquals(Painting.WHITE, colorOf(thumbnail, SHAPE, 0));
      assertEquals(Painting.WHITE, colorOf(thumbnail, SHAPE, 0));
      assertEquals(1, loader.asked());
      loader.arrive(0);
      assertEquals(1, arrivals[0]);
      assertEquals(0xFF0000, colorOf(thumbnail, SHAPE, 0));
   }

   @Test
   void aCardOfAnotherWidthShowsTheScreenshotItHasUntilTheNewOneArrives() throws IOException {
      final PictureLoaderFake          loader    = new PictureLoaderFake();
      final LobbyThumbnail_JavaDesktop thumbnail = new LobbyThumbnail_JavaDesktop(new LobbyResources(folder).installScreenshot("games.png", Color.RED), loader, () -> {
      });
      colorOf(thumbnail, SHAPE, 0);
      loader.arrive(0);
      assertEquals(0xFF0000, colorOf(thumbnail, WIDER_SHAPE, 279));
      assertEquals(2, loader.asked());
   }

   @Test
   void aWindowBeingResizedAsksForOneScreenshotAtATime() throws IOException {
      final PictureLoaderFake          loader    = new PictureLoaderFake();
      final LobbyThumbnail_JavaDesktop thumbnail = new LobbyThumbnail_JavaDesktop(new LobbyResources(folder).installScreenshot("games.png", Color.RED), loader, () -> {
      });
      colorOf(thumbnail, SHAPE, 0);
      colorOf(thumbnail, WIDER_SHAPE, 0);
      assertEquals(1, loader.asked());
      loader.arrive(0);
      colorOf(thumbnail, WIDER_SHAPE, 0);
      assertEquals(2, loader.asked());
   }

}
