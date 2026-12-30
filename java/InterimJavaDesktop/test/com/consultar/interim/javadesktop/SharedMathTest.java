package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.*;
import com.consultar.interim.shared.*;

class SharedMathTest {

   private static final double LARGE = 4503599627370497.0;

   @Test
   void itRoundsToTheNearestWholeNumberAndAHalfAwayFromZeroAsInCpp() {
      assertTrue(SharedMath.round(2.4) == 2);
      assertTrue(SharedMath.round(2.5) == 3);
      assertTrue(SharedMath.round(-2.4) == -2);
      assertTrue(SharedMath.round(-2.5) == -3);
      assertTrue(SharedMath.round(-0.5) == -1);
      assertTrue(SharedMath.round(0) == 0);
   }

   @Test
   void itRoundsDownTheGreatestNumberBelowAHalf() {
      assertTrue(SharedMath.round(0.49999999999999994) == 0);
      assertTrue(SharedMath.round(-0.49999999999999994) == 0);
   }

   @Test
   void itLeavesAWholeNumberTooLargeToHaveDecimalsAsItIs() {
      assertTrue(SharedMath.round(LARGE) == LARGE);
      assertTrue(SharedMath.round(-LARGE) == -LARGE);
   }

   @Test
   void itRoundsToAnIntAsItRoundsToADouble() {
      assertEquals(100, SharedMath.roundToInt(99.5));
      assertEquals(-100, SharedMath.roundToInt(-99.5));
      assertEquals(0, SharedMath.roundToInt(0.4));
   }

   @Test
   void truncatingTakesTheDecimalsAwayTowardsZero() {
      assertEquals(2, SharedConversions.truncated(2.9));
      assertEquals(-2, SharedConversions.truncated(-2.9));
      assertEquals(7, SharedConversions.truncated(7));
   }

}
