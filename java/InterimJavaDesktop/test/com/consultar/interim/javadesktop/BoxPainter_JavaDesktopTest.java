package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.room.*;

class BoxPainter_JavaDesktopTest {

   private static final int CREAM = 0xEFE6CF;
   private static final int BLUE  = 0x4A6FB8;
   private static final int INK   = 0x121417;

   private static Painting paintingOf(final DrawnBox... boxes) {
      return Painting.onWhite(40, 40, graphics -> new BoxPainter_JavaDesktop().paint(graphics, List.of(boxes)));
   }

   @Test
   void aBoxWithoutEdgeFillsItsRectangleWithItsColor() {
      final Painting painting = paintingOf(new DrawnBox(new PageRect(10, 12, 20, 16), 0, CREAM, 0));
      assertEquals(CREAM, painting.colorAt(10, 12));
      assertEquals(CREAM, painting.colorAt(29, 27));
      assertEquals(Painting.WHITE, painting.colorAt(9, 12));
      assertEquals(Painting.WHITE, painting.colorAt(30, 27));
      assertEquals(Painting.WHITE, painting.colorAt(29, 28));
   }

   @Test
   void theEdgeOfABoxIsDrawnInInkInsideItsRectangle() {
      final Painting painting = paintingOf(new DrawnBox(new PageRect(10, 10, 20, 20), 0, CREAM, 2));
      assertEquals(Painting.WHITE, painting.colorAt(9, 20));
      assertEquals(INK, painting.colorAt(10, 20));
      assertEquals(INK, painting.colorAt(11, 20));
      assertEquals(CREAM, painting.colorAt(12, 20));
      assertEquals(CREAM, painting.colorAt(27, 20));
      assertEquals(INK, painting.colorAt(28, 20));
      assertEquals(INK, painting.colorAt(29, 20));
      assertEquals(Painting.WHITE, painting.colorAt(30, 20));
   }

   @Test
   void theCornerOfABoxIsTheRadiusOfItsCurve() {
      final Painting painting = paintingOf(new DrawnBox(new PageRect(10, 10, 20, 20), 10, CREAM, 0));
      assertEquals(Painting.WHITE, painting.colorAt(12, 12));
      assertEquals(CREAM, painting.colorAt(14, 14));
      assertEquals(CREAM, painting.colorAt(20, 11));
   }

   @Test
   void aBoxOnHalfAPixelIsPaintedWhereItIsAndNotRounded() {
      final Painting painting = paintingOf(new DrawnBox(new PageRect(10.5, 10, 20, 20), 0, INK, 0));
      assertTrue(painting.lightnessAt(10, 20) > 120 && painting.lightnessAt(10, 20) < 160);
      assertEquals(INK, painting.colorAt(11, 20));
   }

   @Test
   void theLastBoxIsPaintedOverTheOthers() {
      final Painting painting = paintingOf(new DrawnBox(new PageRect(0, 0, 40, 40), 0, CREAM, 0), new DrawnBox(new PageRect(10, 10, 10, 10), 0, BLUE, 0));
      assertEquals(BLUE, painting.colorAt(15, 15));
      assertEquals(CREAM, painting.colorAt(25, 25));
   }

   @Test
   void aShadowIsPaintedBlurredAndMovedToTheRightAndDown() {
      final BoxShadow shadow   = new BoxShadow(0.5);
      final Painting  painting = Painting.onWhite(80, 80, graphics -> new BoxPainter_JavaDesktop().paint(graphics, List.of(DrawnBox.shadowOf(new PageRect(20, 20, 40, 40), 0, shadow))));
      assertEquals(255 * (1 - BoxShadow.OPACITY), painting.lightnessAt(42, 43), 2);
      assertTrue(painting.lightnessAt(64, 43) < painting.lightnessAt(15, 43));
      assertTrue(painting.lightnessAt(42, 65) < painting.lightnessAt(42, 14));
      assertTrue(painting.lightnessAt(62, 43) > painting.lightnessAt(58, 43));
      assertEquals(255, painting.lightnessAt(78, 43));
   }

}
