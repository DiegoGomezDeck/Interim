package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.*;
import java.io.*;
import java.nio.file.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.host.lobby.*;

class LobbyThumbnail_JavaDesktopTest {

   private static final LobbyCardShape SHAPE = LobbyCardShape.large(240, 100);

   @TempDir
   Path folder;

   @Test
   void theScreenshotFillsTheWidthOfTheCardFromItsTop() throws IOException {
      final LobbyThumbnail_JavaDesktop thumbnail = new LobbyThumbnail_JavaDesktop(new LobbyResources(folder).installScreenshot("games.png", Color.RED));
      final Painting                   painting  = Painting.onWhite(300, 400, graphics -> thumbnail.paint(graphics, SHAPE));
      assertEquals(0xFF0000, painting.colorAt(0, 0));
      assertEquals(0xFF0000, painting.colorAt(239, 319));
      assertEquals(Painting.WHITE, painting.colorAt(240, 0));
      assertEquals(Painting.WHITE, painting.colorAt(0, 320));
   }

   @Test
   void aScreenshotThatCannotBeReadPaintsNothing() throws IOException {
      final Path                       broken    = Files.write(folder.resolve("broken.png"), new byte[] { 1, 2, 3 });
      final LobbyThumbnail_JavaDesktop thumbnail = new LobbyThumbnail_JavaDesktop(broken.toString());
      assertEquals(Painting.WHITE, Painting.onWhite(300, 400, graphics -> thumbnail.paint(graphics, SHAPE)).colorAt(0, 0));
   }

}
