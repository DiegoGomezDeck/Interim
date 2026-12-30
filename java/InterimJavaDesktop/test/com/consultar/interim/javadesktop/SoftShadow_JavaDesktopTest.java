package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.*;
import java.awt.geom.*;
import org.junit.jupiter.api.*;

class SoftShadow_JavaDesktopTest {

   private static final int    SIDE      = 100;
   private static final Shape  SQUARE    = new Rectangle2D.Double(30, 30, 40, 40);
   private static final double DEVIATION = 4;
   private static final double OPACITY   = 0.55;

   private static Painting shadowOf(final Shape shape, final double opacity) {
      return Painting.onWhite(SIDE, SIDE, graphics -> new SoftShadow_JavaDesktop(DEVIATION, opacity).paint(graphics, shape));
   }

   private static double darknessAt(final Painting painting, final int x, final int y) {
      return 1 - (painting.lightnessAt(x, y) / 255.0);
   }

   @Test
   void theMiddleOfALargeShadowIsAsDarkAsItsOpacity() {
      assertEquals(OPACITY, darknessAt(shadowOf(SQUARE, OPACITY), 50, 50), 0.01);
   }

   @Test
   void theShadowIsHalfAsDarkOnTheEdgeOfTheShape() {
      final Painting painting = shadowOf(SQUARE, 1);
      assertEquals(1, darknessAt(painting, 29, 50) + darknessAt(painting, 30, 50), 0.02);
   }

   @Test
   void theShadowFadesAsAGaussianOfItsDeviation() {
      final Painting painting = shadowOf(SQUARE, 1);
      assertEquals(0.177, darknessAt(painting, 26, 50), 0.02);
      assertEquals(0.030, darknessAt(painting, 22, 50), 0.01);
      assertEquals(0, darknessAt(painting, 14, 50), 0.005);
   }

   @Test
   void theShadowIsTheSameOnItsFourSides() {
      final Painting painting = shadowOf(SQUARE, 1);
      assertEquals(painting.lightnessAt(26, 50), painting.lightnessAt(73, 50));
      assertEquals(painting.lightnessAt(26, 50), painting.lightnessAt(50, 26));
      assertEquals(painting.lightnessAt(26, 50), painting.lightnessAt(50, 73));
   }

   @Test
   void theShadowIsLighterOutsideACornerThanOutsideASide() {
      final Painting painting = shadowOf(SQUARE, 1);
      assertTrue(painting.lightnessAt(27, 27) > painting.lightnessAt(27, 50));
   }

   @Test
   void theShadowOfAShapeOnHalfAPixelMovesHalfAPixel() {
      final Painting painting = shadowOf(new Rectangle2D.Double(30.5, 30, 40, 40), 1);
      assertEquals(0.5, darknessAt(painting, 30, 50), 0.02);
   }

}
