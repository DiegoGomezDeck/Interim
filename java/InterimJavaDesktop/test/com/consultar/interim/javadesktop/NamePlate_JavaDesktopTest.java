package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.*;
import java.util.function.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.host.panels.*;

class NamePlate_JavaDesktopTest {

   private static final int      PLATE = 0x3A3F4A;
   private static final PageRect PLACE = new PageRect(20, 10, 160, 16);

   private static Painting paintingOf(final Consumer<Graphics2D> painter) {
      return Painting.onWhite(200, 40, painter);
   }

   @Test
   void theNameIsWrittenInWhiteOnAPlateAsHighAsItsPlace() {
      final Painting painting = paintingOf(graphics -> new NamePlate_JavaDesktop("Dover").paintOnAPlate(graphics, 12, PLACE));
      assertEquals(Painting.WHITE, painting.colorAt(100, 9));
      assertEquals(PLATE, painting.colorAt(100, 10));
      assertEquals(PLATE, painting.colorAt(100, 25));
      assertEquals(Painting.WHITE, painting.colorAt(100, 26));
      assertTrue(painting.lightestIn(90, 12, 20, 12) > 200);
   }

   @Test
   void thePlateIsAsWideAsItsNameAndFivePointsOnEachSide() {
      final Painting painting = paintingOf(graphics -> new NamePlate_JavaDesktop("Dover").paintOnAPlate(graphics, 12, PLACE));
      final int      width    = painting.widthOf(PLATE, 11);
      final double   written  = NamePlate_JavaDesktop.widthOf("Dover", 12);
      assertEquals(written + 10, width, 6);
      assertEquals(painting.firstOf(PLATE, 11) - 20, 180 - painting.firstOf(PLATE, 11) - width, 1);
   }

   @Test
   void aNameWithoutPlateIsWrittenInInkInTheMiddleOfItsPlace() {
      final Painting painting = paintingOf(graphics -> new NamePlate_JavaDesktop("Dover").paint(graphics, 12, PLACE));
      assertEquals(0, painting.widthOf(PLATE, 11));
      assertTrue(painting.darkestIn(80, 10, 40, 16) < 80);
      assertEquals(255, painting.darkestIn(20, 10, 40, 16));
      assertEquals(255, painting.darkestIn(140, 10, 40, 16));
   }

   @Test
   void aNameFromItsLeftStartsThereAndItsPlateIsSixteenPointsHigh() {
      final Painting painting = paintingOf(graphics -> new NamePlate_JavaDesktop("Ethernet").paintFrom(graphics, new PagePoint(30, 20)));
      assertEquals(Painting.WHITE, painting.colorAt(29, 20));
      assertEquals(PLATE, painting.colorAt(31, 20));
      assertEquals(Painting.WHITE, painting.colorAt(50, 11));
      assertEquals(PLATE, painting.colorAt(50, 12));
      assertEquals(PLATE, painting.colorAt(50, 27));
      assertEquals(Painting.WHITE, painting.colorAt(50, 28));
   }

}
