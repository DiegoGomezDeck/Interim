package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.*;
import com.consultar.interim.host.session.*;

class RealTimePacerTest {

   private static final double START_MILLIS                  = 5000;
   private static final double SIXTY_HERTZ_FRAME_MILLIS      = 1000.0 / 60;
   private static final double ONE_TWENTY_HERTZ_FRAME_MILLIS = 1000.0 / 120;

   private final RealTimePacer pacer = new RealTimePacer();

   private static void assertWholeCyclesOf(final long exact, final long cycles) {
      assertTrue((cycles == exact) || (cycles == (exact - 1)), cycles + " cycles, not the " + exact + " whole cycles");
   }

   private static long cyclesInOneSecondOfFrames(final int framesPerSecond) {
      final RealTimePacer pacer  = new RealTimePacer();
      long                cycles = pacer.cyclesFor(START_MILLIS);
      for (int frame = 1; frame <= framesPerSecond; frame++) {
         cycles += pacer.cyclesFor(START_MILLIS + ((1000.0 * frame) / framesPerSecond));
      }
      return cycles;
   }

   @Test
   void theFirstFrameStartsTheClockAndRunsNoCycles() {
      assertEquals(0, pacer.cyclesFor(START_MILLIS));
   }

   @Test
   void aFrameRunsTheCyclesARealAltoRunsInTheTimeSinceThePreviousOne5880000ASecond() {
      pacer.cyclesFor(START_MILLIS);
      assertWholeCyclesOf(98000, pacer.cyclesFor(START_MILLIS + SIXTY_HERTZ_FRAME_MILLIS));
      assertWholeCyclesOf(49000, pacer.cyclesFor(START_MILLIS + SIXTY_HERTZ_FRAME_MILLIS + ONE_TWENTY_HERTZ_FRAME_MILLIS));
   }

   @Test
   void theFractionOfACycleGoesToTheNextFrameSoASecondOfFramesAtAnyRateRunsASecondOfCycles() {
      for (final int framesPerSecond : new int[] { 60, 120, 144, 75, 33, 241 }) {
         assertWholeCyclesOf(5880000, cyclesInOneSecondOfFrames(framesPerSecond));
      }
   }

   @Test
   void aFrameRunsTheCyclesOf50MillisecondsAtMostAndOwesNothingForTheRest() {
      pacer.cyclesFor(START_MILLIS);
      assertEquals(50, RealTimePacer.MAX_FRAME_MILLIS);
      assertEquals(294000, pacer.cyclesFor(10000));
      assertWholeCyclesOf(98000, pacer.cyclesFor(10000 + SIXTY_HERTZ_FRAME_MILLIS));
   }

   @Test
   void noTimeOrAClockThatWentBackRunsNoCyclesAndPacesTheNextFrameFromThen() {
      pacer.cyclesFor(START_MILLIS);
      assertEquals(0, pacer.cyclesFor(START_MILLIS));
      assertEquals(0, pacer.cyclesFor(4000));
      assertWholeCyclesOf(98000, pacer.cyclesFor(4000 + SIXTY_HERTZ_FRAME_MILLIS));
   }

}
