package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.*;

class DecimalText_JavaDesktopTest {

   private static final int APPENDS = 100000;

   private final StringBuilder text = new StringBuilder();

   private String textOf(final double value, final int decimals) {
      text.setLength(0);
      DecimalText_JavaDesktop.appendTo(text, value, decimals);
      return text.toString();
   }

   private void appendManyTimes() {
      for (int append = 0; append < APPENDS; append++) {
         text.setLength(0);
         DecimalText_JavaDesktop.appendTo(text, append / 7.0, 2);
      }
   }

   @Test
   void itAppendsANumberWithTheDecimalsAskedRoundedToTheNearest() {
      assertEquals("5.9", textOf(5.88, 1));
      assertEquals("17.6", textOf(17.64, 1));
      assertEquals("1.00", textOf(1, 2));
      assertEquals("0.05", textOf(0.05, 2));
      assertEquals("0.0", textOf(0, 1));
      assertEquals("123.457", textOf(123.4567, 3));
   }

   @Test
   void itRoundsAHalfAwayFromZeroAsSharedMathDoes() {
      assertEquals("2.3", textOf(2.25, 1));
      assertEquals("0.13", textOf(0.125, 2));
   }

   @Test
   void itAppendsToWhatTheTextHolds() {
      text.append("at ");
      DecimalText_JavaDesktop.appendTo(text, 3.14159, 2);
      assertEquals("at 3.14", text.toString());
   }

   @Test
   void appendingMakesNoObject() {
      text.ensureCapacity(16);
      assertTrue(ThreadAllocation.allocatedBytesOf(this::appendManyTimes) < APPENDS);
   }

}
