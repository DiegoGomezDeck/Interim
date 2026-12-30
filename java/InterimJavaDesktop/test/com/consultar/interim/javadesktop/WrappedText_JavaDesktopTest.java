package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.*;
import java.util.*;
import org.junit.jupiter.api.*;

class WrappedText_JavaDesktopTest {

   private static final Font   FONT = new Font(Font.SANS_SERIF, Font.PLAIN, 14);
   private static final double WIDE = 1000;

   private static WrappedText_JavaDesktop wrapped(final String text, final double width, final int mostLines) {
      return new WrappedText_JavaDesktop(text, FONT, width, mostLines);
   }

   private static double widthOf(final String text) {
      return FONT.getStringBounds(text, WrappedText_JavaDesktop.SMOOTH).getWidth();
   }

   @Test
   void aTextThatFitsIsOneLine() {
      assertEquals(java.util.List.of("one two three"), wrapped("one two three", WIDE, 2).lines());
   }

   @Test
   void aTextTooWideGoesOnInTheNextLineAtAWord() {
      assertEquals(java.util.List.of("one two", "three"), wrapped("one two three", widthOf("one two t"), 2).lines());
   }

   @Test
   void aTextWithMoreLinesThanTheMostEndsInAnEllipsisInsideItsWidth() {
      final double                 width = widthOf("one two t");
      final java.util.List<String> lines = wrapped("one two three four five six", width, 2).lines();
      assertEquals(2, lines.size());
      assertTrue(lines.get(1).startsWith("three"), lines.get(1));
      assertTrue(lines.get(1).endsWith("…"), lines.get(1));
      assertTrue(widthOf(lines.get(1)) <= width);
   }

   @Test
   void anEmptyTextHasNoLinesAndNoHeight() {
      assertEquals(Collections.emptyList(), wrapped("", WIDE, 2).lines());
      assertEquals(0, wrapped("", WIDE, 2).height());
   }

   @Test
   void aTextWithNoWidthHasNoLines() {
      assertEquals(Collections.emptyList(), wrapped("one", 0, 2).lines());
      assertEquals(Collections.emptyList(), wrapped("one", -32, 2).lines());
   }

   @Test
   void twoLinesAreTwiceAsHighAsOne() {
      final double one = wrapped("one", WIDE, 2).height();
      assertTrue(one >= 14);
      assertEquals(2 * one, wrapped("one two three", widthOf("one two t"), 2).height());
   }

   @Test
   void itIsPaintedInsideItsHeightFromTheTopOfItsPlace() {
      final WrappedText_JavaDesktop text     = wrapped("HHHH", WIDE, 1);
      final Painting                painting = Painting.onWhite(100, 100, graphics -> text.paint(graphics, Color.BLACK, 10, 20));
      assertEquals(0xFF, painting.darkestIn(0, 0, 100, 20));
      assertTrue(painting.darkestIn(10, 20, 80, (int) text.height()) < 100);
      assertEquals(0xFF, painting.darkestIn(0, 20 + (int) text.height(), 100, 40));
   }

}
