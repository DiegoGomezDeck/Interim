package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.dover.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.host.session.*;

class InterimMachine_JavaDesktopTest {

   private static final double NOON_MILLIS = 43200000;
   private static final int    SHOWS       = 10000;
   private static final int    TITLE_BYTES = 128;

   private static class NoonClock implements MillisClock {

      @Override
      public void dispose() {
      }

      @Override
      public double nowMillis() {
         return NOON_MILLIS;
      }

   }

   private final InterimMachine_JavaDesktop machine    = new InterimMachine_JavaDesktop(new NoonClock(), "xmsmall.dsk");
   private final AltoViewSpy                view       = new AltoViewSpy();
   private final Speed                      realTime   = new Speed(5880000, 1000, 50, 200);
   private final Speed                      threeTimes = new Speed(17640000, 1000, 50, 200);

   private void showInTheView() {
      machine.showIn(view, XmsmallResources.altoIIXMSession(machine));
   }

   private void showRealTimeAgainAndAgain() {
      for (int show = 0; show < SHOWS; show++) {
         machine.showSpeed(realTime);
      }
   }

   private void showRealTimeAndThreeTimesInTurn() {
      for (int show = 0; show < SHOWS; show += 2) {
         machine.showSpeed(realTime);
         machine.showSpeed(threeTimes);
      }
   }

   @Test
   void itTellsTheTimeOfTheClockItIsGiven() {
      assertEquals(NOON_MILLIS, machine.nowMillis());
   }

   @Test
   void itShowsNothingBeforeItIsShownInAViewAndThenOnlyTheScreenItStartsWith() {
      machine.showFrame();
      machine.showHalt("halted", 0);
      showInTheView();
      assertEquals(1, view.frames);
      assertEquals(List.of("Interim: xmsmall.dsk"), view.titles);
   }

   @Test
   void aViewItIsShownInGetsTheTitleOfThePackAndEachFrame() {
      showInTheView();
      machine.showFrame();
      machine.showFrame();
      assertEquals("Interim: xmsmall.dsk", view.title());
      assertEquals(3, view.frames);
   }

   @Test
   void itIsTheRunningMachineOfARoomWithTheSessionItIsShownWith() {
      final InterimSession session = XmsmallResources.altoIIXMSession(machine);
      final RunningMachine running = machine;
      machine.showIn(view, session);
      assertSame(session, running.session());
   }

   @Test
   void theTitleShowsTheSpeedInMegacyclesASecondAndAsARatioOfRealTimeAsSpeedTextDoesInCpp() {
      showInTheView();
      machine.showSpeed(new Speed(5880000, 1000, 50, 200));
      assertEquals("Interim: xmsmall.dsk · 5.9 Mcycles/s · 1.00× real time", view.title());
      machine.showSpeed(new Speed(17640000, 1000, 50, 200));
      assertEquals("Interim: xmsmall.dsk · 17.6 Mcycles/s · 3.00× real time", view.title());
   }

   @Test
   void aViewItIsShownInWithAnAltoThatStartsOffSaysOffInTheTitle() {
      final InterimSession session = XmsmallResources.altoIIXMSession(machine);
      session.powerOff();
      machine.showIn(view, session);
      assertEquals("Interim: xmsmall.dsk · off", view.title());
   }

   @Test
   void eachSheetItsAltoPrintsItTellsItsViewHowManyThereAre() {
      showInTheView();
      assertEquals(0, view.sheets);
      machine.session().putBackInPrintTray(new PrintedPage());
      machine.pagePrinted(machine.session().printTray());
      assertEquals(1, view.sheets);
   }

   @Test
   void aViewItIsShownInLaterIsToldTheSheetsThatWereAlreadyPrinted() {
      final InterimSession session = XmsmallResources.altoIIXMSession(machine);
      session.putBackInPrintTray(new PrintedPage());
      session.putBackInPrintTray(new PrintedPage());
      machine.showIn(view, session);
      assertEquals(2, view.sheets);
   }

   @Test
   void itRunsTheSessionItIsShownWith() {
      final InterimSession session = XmsmallResources.altoIIXMSession(machine);
      machine.showIn(view, session);
      assertSame(session, machine.session());
   }

   @Test
   void showingItsPowerShowsInTheTitleAndTheViewWhetherItsAltoIsOnOrOff() {
      final InterimSession session = XmsmallResources.altoIIXMSession(machine);
      machine.showIn(view, session);
      session.powerOff();
      machine.showPower(false);
      assertEquals("Interim: xmsmall.dsk · off", view.title());
      session.powerOn();
      machine.showPower(true);
      assertEquals("Interim: xmsmall.dsk", view.title());
      assertEquals(List.of(true, false, true), view.powers);
   }

   @Test
   void showingItsPowerShowsTheScreenOfItsAltoAsItIsThenAsIOSDoes() {
      final InterimSession session = XmsmallResources.altoIIXMSession(machine);
      machine.showIn(view, session);
      final int frames = view.frames;
      session.powerOff();
      machine.showPower(false);
      assertEquals(frames + 1, view.frames);
   }

   @Test
   void theTitleShowsWhyTheAltoHaltedAfterItsLastSpeed() {
      showInTheView();
      machine.showSpeed(new Speed(5880000, 1000, 50, 200));
      machine.showHalt("task 0 (emulator) mpc 0: F2 17 not emulated yet", 123);
      assertEquals("Interim: xmsmall.dsk · 5.9 Mcycles/s · 1.00× real time · halted: task 0 (emulator) mpc 0: F2 17 not emulated yet", view.title());
   }

   @Test
   void theTitleShowsASpeedUnderOneMegacycleWithItsLeadingZeros() {
      showInTheView();
      machine.showSpeed(new Speed(294000, 1000, 50, 200));
      assertEquals("Interim: xmsmall.dsk · 0.3 Mcycles/s · 0.05× real time", view.title());
   }

   @Test
   void aSpeedThatReadsAsTheLastOneLeavesTheTitleAsItIs() {
      showInTheView();
      machine.showSpeed(realTime);
      machine.showSpeed(new Speed(5880001, 1000, 60, 210));
      assertEquals(2, view.titles.size());
   }

   @Test
   void aSecondViewItIsShownInGetsTheTitleAsTheFirstDid() {
      final AltoViewSpy second = new AltoViewSpy();
      showInTheView();
      machine.showIn(second, XmsmallResources.altoIIXMSession(machine));
      assertEquals("Interim: xmsmall.dsk", second.title());
   }

   @Test
   void showingASpeedThatReadsAsTheLastOneMakesNoObject() {
      showInTheView();
      assertTrue(ThreadAllocation.allocatedBytesOf(this::showRealTimeAgainAndAgain) < SHOWS);
   }

   @Test
   void showingAnotherSpeedMakesLittleMoreThanItsTitle() {
      showInTheView();
      assertTrue(ThreadAllocation.allocatedBytesOf(this::showRealTimeAndThreeTimesInTurn) < SHOWS * TITLE_BYTES);
   }

   @Test
   void eachMeasuredSecondReachesTheViewForTheBarsOfItsTitle() {
      showInTheView();
      machine.showSpeed(realTime);
      machine.showSpeed(threeTimes);
      assertEquals(2, view.speeds);
      assertSame(threeTimes, view.speed);
   }

   @Test
   void aHaltReachesTheViewWithItsReasonAndCycleForTheCard() {
      showInTheView();
      machine.showHalt("a breakpoint", 1234);
      assertEquals("a breakpoint at 1234", view.halt);
   }

}
