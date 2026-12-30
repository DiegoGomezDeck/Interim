package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.*;
import com.consultar.interim.host.panels.*;

class StickerPainter_JavaDesktopTest {

   private static final int      PAPER = 0xFBF9F2;
   private static final PageRect LABEL = new PageRect(20, 10, 160, 20);

   private static Painting stickerOf(final String name) {
      return Painting.onWhite(200, 40, graphics -> new StickerPainter_JavaDesktop().paint(graphics, name, 12, LABEL));
   }

   @Test
   void theNameIsWrittenInInkOnPaperAsHighAsItsLabel() {
      final Painting painting = stickerOf("Maxc");
      assertEquals(Painting.WHITE, painting.colorAt(100, 9));
      assertEquals(PAPER, painting.colorAt(100, 12));
      assertEquals(PAPER, painting.colorAt(100, 28));
      assertEquals(Painting.WHITE, painting.colorAt(100, 30));
      assertTrue(painting.darkestIn(90, 13, 20, 14) < 80);
   }

   @Test
   void theStickerHasAThinEdgeInInk() {
      assertTrue(stickerOf("Maxc").darkestIn(100, 10, 1, 1) < 120);
   }

   @Test
   void theStickerIsAsWideAsItsNameAndSixPointsOnEachSide() {
      assertEquals(NamePlate_JavaDesktop.widthOf("Maxc", 12) + 12, stickerOf("Maxc").widthOf(PAPER, 12), 4);
   }

   @Test
   void aNameTooLongForItsLabelIsCutWithAnEllipsisAndStaysInside() {
      final String   name     = "The print server of the second floor of building 35";
      final Painting painting = stickerOf(name);
      assertEquals(160, painting.widthOf(PAPER, 12), 4);
      assertEquals(255, painting.darkestIn(0, 0, 20, 40));
      assertEquals(255, painting.darkestIn(180, 0, 20, 40));
      assertTrue(StickerPainter_JavaDesktop.cut(name, 12, 148).endsWith("…"));
      assertTrue(NamePlate_JavaDesktop.widthOf(StickerPainter_JavaDesktop.cut(name, 12, 148), 12) <= 148);
   }

   @Test
   void aNameThatFitsIsNotCut() {
      assertEquals("Maxc", StickerPainter_JavaDesktop.cut("Maxc", 12, 148));
   }

}
