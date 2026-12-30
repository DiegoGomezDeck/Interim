package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.*;
import java.awt.image.*;
import java.util.concurrent.*;
import javax.swing.*;
import org.junit.jupiter.api.*;

class BackgroundPictureLoader_JavaDesktopTest {

   private static final Image PICTURE = new BufferedImage(1, 1, BufferedImage.TYPE_INT_RGB);

   @Test
   @Timeout(10)
   void itReadsThePictureOutsideTheThreadOfTheWindowAndGivesItInThatThread() throws Exception {
      final CompletableFuture<Boolean> readInTheWindowsThread  = new CompletableFuture<>();
      final CompletableFuture<Boolean> givenInTheWindowsThread = new CompletableFuture<>();
      final CompletableFuture<Image>   given                   = new CompletableFuture<>();
      SwingUtilities.invokeAndWait(() -> new BackgroundPictureLoader_JavaDesktop().load(() -> {
         readInTheWindowsThread.complete(SwingUtilities.isEventDispatchThread());
         return PICTURE;
      }, picture -> {
         givenInTheWindowsThread.complete(SwingUtilities.isEventDispatchThread());
         given.complete(picture);
      }));
      assertSame(PICTURE, given.get());
      assertFalse(readInTheWindowsThread.get());
      assertTrue(givenInTheWindowsThread.get());
   }

}
