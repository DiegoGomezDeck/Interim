package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.image.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.dover.*;
import com.consultar.interim.host.printing.*;

class SheetThumbnail_JavaDesktopTest {

   private static final int HEIGHT = 110;

   private static int lightnessAt(final BufferedImage thumbnail, final int x, final int y) {
      return thumbnail.getRGB(x, y) & 0xFF;
   }

   private static PrintedPage inkedOnItsTopHalf() {
      final PrintedPage sheet = BlankSheet.printed();
      for (int scanLine = 0; scanLine < PrintedPage.SCANLINES; scanLine++) {
         for (int word = PrintedPage.SCANLINE_WORDS / 2; word < PrintedPage.SCANLINE_WORDS; word++) {
            sheet.setWord(scanLine, word, (short) 0xFFFF);
         }
      }
      return sheet;
   }

   @Test
   void aThumbnailIsAsHighAsTheTrayAsksWithTheProportionsOfTheSheet() {
      final BufferedImage thumbnail = SheetThumbnail_JavaDesktop.of(BlankSheet.printed(), HEIGHT);
      assertEquals(HEIGHT, thumbnail.getHeight());
      assertEquals(Math.round(HEIGHT * (double) SheetPixels.WIDTH / SheetPixels.HEIGHT), thumbnail.getWidth());
   }

   @Test
   void aBlankSheetIsWhite() {
      assertEquals(0xFF, lightnessAt(SheetThumbnail_JavaDesktop.of(BlankSheet.printed(), HEIGHT), 40, 50));
   }

   @Test
   void theInkOfTheSheetIsDarkWhereSheetPixelsPutsIt() {
      final BufferedImage thumbnail = SheetThumbnail_JavaDesktop.of(inkedOnItsTopHalf(), HEIGHT);
      assertEquals(0, lightnessAt(thumbnail, 40, 10));
      assertEquals(0xFF, lightnessAt(thumbnail, 40, 100));
   }

}
