package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.image.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.display.*;
import com.consultar.interim.host.screen.*;

class ScreenImage_JavaDesktopTest {

   private static final int BLACK = 0xFF000000;
   private static final int WHITE = 0xFFFFFFFF;

   private final FrameBuffer             frame     = new FrameBuffer();
   private final AltoScreen              altoScreen = new FrameBufferScreen(frame);
   private final ScreenImage_JavaDesktop screen    = new ScreenImage_JavaDesktop();

   @Test
   void theImageIsAsLargeAsTheAltoScreen() {
      assertEquals(606, screen.image().getWidth());
      assertEquals(808, screen.image().getHeight());
   }

   @Test
   void aBlackFrameIsABlackImage() {
      screen.paint(altoScreen);
      assertEquals(BLACK, screen.image().getRGB(0, 0));
      assertEquals(BLACK, screen.image().getRGB(605, 807));
   }

   @Test
   void aZeroWordIsSixteenWhitePixels() {
      frame.drawWord(5, 2, (short) 0);
      screen.paint(altoScreen);
      assertEquals(BLACK, screen.image().getRGB(31, 5));
      assertEquals(WHITE, screen.image().getRGB(32, 5));
      assertEquals(WHITE, screen.image().getRGB(47, 5));
      assertEquals(BLACK, screen.image().getRGB(48, 5));
      assertEquals(BLACK, screen.image().getRGB(32, 4));
   }

   @Test
   void theLeftmostBitOfAWordIsItsLeftmostPixel() {
      frame.drawWord(0, 0, (short) 0100000);
      screen.paint(altoScreen);
      assertEquals(BLACK, screen.image().getRGB(0, 0));
      assertEquals(WHITE, screen.image().getRGB(1, 0));
   }

   @Test
   void theLastPixelOfTheLastScanlineIsTheFourteenthBitOfItsLastWord() {
      frame.drawWord(807, 37, (short) 0177773);
      screen.paint(altoScreen);
      assertEquals(BLACK, screen.image().getRGB(604, 807));
      assertEquals(WHITE, screen.image().getRGB(605, 807));
   }

   @Test
   void aNewFrameIsPaintedOverThePreviousOneInTheSameImage() {
      final BufferedImage image = screen.image();
      frame.drawWord(9, 9, (short) 0);
      screen.paint(altoScreen);
      frame.drawWord(9, 9, (short) 0177777);
      screen.paint(altoScreen);
      assertSame(image, screen.image());
      assertEquals(BLACK, image.getRGB(144, 9));
   }

}
