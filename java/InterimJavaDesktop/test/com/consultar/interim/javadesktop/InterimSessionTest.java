package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.disk.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.host.screen.*;
import com.consultar.interim.host.session.*;
import com.consultar.interim.input.*;
import com.consultar.interim.microcode.*;

class InterimSessionTest {

   private static final double FRAME_MILLIS         = 20;
   private static final int    CYCLES_IN_TEN_MILLIS = 58800;
   private static final int    FRAMES_IN_ONE_SECOND = 50;
   private static final short  ALL_BLACK            = (short) 0177777;

   private final InterimSessionHostSpy host = new InterimSessionHostSpy();

   private InterimSession session() {
      return XmsmallResources.altoIIXMSession(host);
   }

   private void stepTwoFrames(final InterimSession session) {
      session.step();
      host.setNowMillis(FRAME_MILLIS);
      session.step();
   }

   @Test
   void theFirstStepRunsNoCyclesThenEachRunsThoseARealAltoRunsInTheHostTimeSinceThePreviousStep() {
      final InterimSession session = session();
      session.step();
      assertEquals(0, session.cycles());
      host.setNowMillis(10);
      session.step();
      assertEquals(CYCLES_IN_TEN_MILLIS, session.cycles());
      assertFalse(session.isHalted());
   }

   @Test
   void eachFrameItRanIsShownToTheHostThenItsActivity() {
      stepTwoFrames(session());
      assertEquals(List.of("frame", "activity", "frame", "activity"), host.shown);
   }

   @Test
   void theHostIsShownTheSpeedOnceASecondWithTheTimeAFrameTookToRunAndBeShown() {
      final InterimSession session = session();
      for (int frame = 0; frame <= FRAMES_IN_ONE_SECOND; frame++) {
         host.setNowMillis(frame * FRAME_MILLIS);
         session.step();
      }
      assertEquals(1, host.speeds.size());
      assertEquals(1.0, host.speeds.get(0).realTimeRatio(), 0.001);
      assertEquals(InterimSessionHostSpy.DRAW_MILLIS, host.speeds.get(0).millisPerFrame(), 1e-9);
      assertEquals("speed", host.shown.get(host.shown.size() - 2));
   }

   @Test
   void aKeyPressedAndReleasedBetweenTwoStepsIsReleasedOnceHeldSixFieldsTwoStepsOfTheLongestFrame() {
      final InterimSession session = session();
      session.step();
      session.input().pacer().keyDown(AltoKey.A);
      session.input().pacer().keyUp(AltoKey.A);
      assertTrue(session.input().pacer().hasWaitingChanges());
      host.setNowMillis(RealTimePacer.MAX_FRAME_MILLIS);
      session.step();
      assertTrue(session.input().pacer().hasWaitingChanges());
      host.setNowMillis(2 * RealTimePacer.MAX_FRAME_MILLIS);
      session.step();
      assertFalse(session.input().pacer().hasWaitingChanges());
   }

   @Test
   void aMouseMoveBetweenTwoStepsIsOverByTheEndOfTheNextStepOfHalfAFieldOrMore() {
      final InterimSession session = session();
      session.step();
      session.input().mouseMoved(-40, 25);
      assertTrue(session.input().mouseHand().isMoving());
      host.setNowMillis(RealTimePacer.MAX_FRAME_MILLIS);
      session.step();
      assertFalse(session.input().mouseHand().isMoving());
   }

   @Test
   void aPackLoadedInADriveShowsTheDriveLoadedInTheFrameActivity() {
      final InterimSession session = session();
      session.step();
      session.loadPack(DiskUnit.DP0, XmsmallResources.xmsmall());
      session.step();
      assertEquals(List.of(false, true), host.drive0Loaded);
   }

   @Test
   void theScreenIsTheFrameBufferOf606By808PointsAllBlackBeforeTheDisplayControllerDraws() {
      final AltoScreen screen = session().screen();
      assertEquals(606, screen.width());
      assertEquals(808, screen.height());
      assertEquals(ALL_BLACK, screen.word(807, 0));
   }

   @Test
   void theHostIsToldOnceThatTheAltoHaltedWhyAndAtWhichCycleAfterTheFrameAndItsActivity() {
      final InterimSession session = session();
      session.machine().connect(Task.EMULATOR, new RefusingFunctionsFake());
      stepTwoFrames(session);
      host.setNowMillis(2 * FRAME_MILLIS);
      session.step();
      assertTrue(session.isHalted());
      assertEquals(session.haltReason(), host.haltReason);
      assertEquals(session.cycles(), host.haltCycles);
      assertEquals(List.of("frame", "activity", "frame", "activity halted", "halt", "frame", "activity halted"), host.shown);
   }

   @Test
   void asACycledMachineItRunsOneCycleATurnBetweenTheStartOfAFrameAndItsEndWhereItShowsTheFrame() {
      final InterimSession session = session();
      final CycledMachine  cycled  = session;
      session.input().mouseMoved(-40, 25);
      cycled.startFrame(0);
      for (int cycle = 0; cycle < CYCLES_IN_TEN_MILLIS; cycle++) {
         cycled.cycle();
      }
      assertEquals(CYCLES_IN_TEN_MILLIS, session.cycles());
      assertTrue(host.shown.isEmpty());
      assertFalse(session.input().mouseHand().isMoving());
      cycled.endFrame();
      assertEquals(List.of("frame", "activity"), host.shown);
      assertFalse(cycled.isHalted());
   }

   @Test
   void poweredOffItRunsNoCycleShowsTheHostNothingAndItsScreenIsBlack() {
      final InterimSession session = session();
      final AltoScreen     screen  = session.screen();
      assertFalse(session.isOff());
      stepTwoFrames(session);
      host.shown.clear();
      session.powerOff();
      host.setNowMillis(2 * FRAME_MILLIS);
      session.step();
      assertTrue(session.isOff());
      assertTrue(session.isHalted());
      assertEquals(0, session.cycles());
      assertTrue(host.shown.isEmpty());
      assertSame(screen, session.screen());
      assertEquals(ALL_BLACK, screen.word(0, 0));
   }

   @Test
   void poweredOnAgainItStartsColdAtCycle0AndRunsAnAltoThatHadHalted() {
      final InterimSession session = session();
      session.machine().connect(Task.EMULATOR, new RefusingFunctionsFake());
      stepTwoFrames(session);
      assertTrue(session.isHalted());
      session.powerOff();
      session.powerOn();
      assertFalse(session.isOff());
      assertFalse(session.isHalted());
      assertEquals(0, session.cycles());
   }

   @Test
   void poweredOnAgainItHasTheSamePackInItsDrive() {
      final InterimSession session = session();
      session.loadPack(DiskUnit.DP0, XmsmallResources.xmsmall());
      session.powerOff();
      session.powerOn();
      session.startFrame(0);
      session.endFrame();
      assertEquals(List.of(true), host.drive0Loaded);
   }

}
