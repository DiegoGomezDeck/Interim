package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.*;
import com.consultar.interim.host.session.*;
import com.consultar.interim.timing.*;

class AltoTitle_JavaDesktopTest {

   private static final double SECOND = 1000;

   private final AltoTitle_JavaDesktop title = new AltoTitle_JavaDesktop("101");

   static Speed speedAt(final double ratio) {
      return new Speed((long) (AltoTiming.CYCLES_PER_SECOND * ratio), SECOND, 60, SECOND);
   }

   @Test
   void itHasItsLabelAndNoSpeedUntilTheFirstSecondIsMeasured() {
      assertEquals("101", title.label());
      assertFalse(title.isMeasured());
      assertEquals(0, title.bars().size());
   }

   @Test
   void eachMeasuredSecondAddsABarAndShowsItsRatio() {
      title.showSpeed(speedAt(1));
      title.showSpeed(speedAt(0.5));
      assertTrue(title.isMeasured());
      assertEquals(2, title.bars().size());
      assertEquals("0.50×", title.figure());
      assertTrue(title.isBelowRealTime());
   }

   @Test
   void itKeepsItsOwnCopyOfTheSpeedThatTheMeterReuses() {
      final Speed reused = speedAt(1);
      title.showSpeed(reused);
      reused.measure(0, SECOND, 60, SECOND);
      assertEquals(1, title.bars().heightOf(0));
   }

   @Test
   void anAltoThatIsSwitchedOffForgetsItsSpeed() {
      title.showSpeed(speedAt(1));
      title.clearSpeed();
      assertFalse(title.isMeasured());
      assertEquals("", title.figure());
   }

}
