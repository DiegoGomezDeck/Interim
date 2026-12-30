package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.audio.*;
import com.consultar.interim.dover.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.shared.*;

class RunningRoomCommands_JavaDesktopTest {

   private static final double FRAME_MILLIS      = 20;
   private static final double MILLIS_OF_A_PAUSE = 5000;
   private static final int    ONLY              = 0;
   private static final int    A                 = 0x04;
   private static final int    RIGHT             = 1;
   private static final String TWO               = """
         {"name": "Two", "machines": [
           {"label": "Left", "hostAddress": "101", "printer": "dover", "drive0": null},
           {"label": "Right", "hostAddress": "102", "printer": "dover", "drive0": null}]}""";

   private static final class Rig {

      final MillisClockFake                 host     = new MillisClockFake();
      final RoomClock                       clock    = new RoomClock(host);
      final RoomLockSpy                     lock     = new RoomLockSpy();
      final List<String>                    shown    = new ArrayList<>();
      final InterimMachine_JavaDesktop      machine  = new InterimMachine_JavaDesktop(clock, "xmsmall");
      final Room                            room;
      final RunningRoom                     running;
      final RunningRoomCommands_JavaDesktop commands;
      double                                millis   = 0;

      Rig() {
         this(XmsmallResources.xmsmallRun());
      }

      Rig(final Run run) {
         room = new Room(run);
         machine.showIn(new AltoViewSpy() {

            @Override
            public void showPower(final boolean on) {
               shown.add((on ? "on" : "off") + (lock.isLocked() ? " with the room locked" : ""));
            }

         }, XmsmallResources.altoIIXMSession(machine));
         shown.clear();
         running  = new RunningRoom(room, List.of(machine), new NoAudioSink(), clock, lock, new HostTurns(room.lanes()));
         commands = new RunningRoomCommands_JavaDesktop(room, List.of(machine), running, lock);
      }

      void stepAfter(final double millisLater) {
         millis += millisLater;
         host.setNowMillis(millis);
         running.step();
      }

      void runAFrame() {
         stepAfter(0);
         stepAfter(FRAME_MILLIS);
      }

      void print(final int... bitsPerInch) {
         for (final int sheet : bitsPerInch) {
            machine.session().putBackInPrintTray(BlankSheet.at(sheet));
         }
      }

      List<Integer> bitsPerInchOfItsSheets() {
         return commands.printedSheets(ONLY).stream().map(PrintedPage::bitsPerInch).toList();
      }

      long cycles() {
         return machine.session().cycles();
      }

   }

   @Test
   void pausedTheRoomRunsNoCycleAndResumedItGoesOnFromWhereItWasWithNoCycleForTheTimeThatWentBy() {
      final Rig rig         = new Rig();
      final Rig neverPaused = new Rig();
      rig.runAFrame();
      neverPaused.runAFrame();
      final long cycles = rig.cycles();
      rig.commands.pause();
      assertTrue(rig.commands.isPaused());
      rig.stepAfter(MILLIS_OF_A_PAUSE);
      assertEquals(cycles, rig.cycles());
      rig.commands.resume();
      assertFalse(rig.commands.isPaused());
      rig.stepAfter(FRAME_MILLIS);
      neverPaused.stepAfter(FRAME_MILLIS);
      assertTrue(rig.cycles() > cycles);
      assertEquals(neverPaused.cycles(), rig.cycles());
   }

   @Test
   void itTurnsTheAltoOffAndOnAndItsMachineShowsItsPowerWhileTheRoomIsStillLocked() {
      final Rig rig = new Rig();
      rig.runAFrame();
      rig.commands.powerOff(ONLY);
      rig.stepAfter(FRAME_MILLIS);
      assertTrue(rig.machine.session().isOff());
      assertEquals(0, rig.cycles());
      rig.commands.powerOn(ONLY);
      rig.runAFrame();
      assertTrue(rig.cycles() > 0);
      assertEquals(List.of("off with the room locked", "on with the room locked"), rig.shown);
      assertFalse(rig.lock.isLocked());
   }

   @Test
   void pausedTheKeysOfTheRoomGoToNoAlto() {
      final Rig rig = new Rig();
      rig.commands.pause();
      rig.running.input().keyDown(A);
      assertTrue(rig.machine.session().input().isAtRest());
      rig.commands.resume();
      rig.running.input().keyDown(A);
      assertFalse(rig.machine.session().input().isAtRest());
   }

   @Test
   void thePrintedSheetsOfAnAltoAreInTheOrderOfThePileOfItsRunsPrinterTheLastOneOnTopFromTheDoverAndThePrintedOrderFromTheHyType() {
      final Rig dover  = new Rig(XmsmallResources.committedRun("spruce-print"));
      final Rig hyType = new Rig(XmsmallResources.committedRun("gypsy"));
      dover.print(1, 2, 3);
      hyType.print(1, 2, 3);
      assertEquals(List.of(3, 2, 1), dover.bitsPerInchOfItsSheets());
      assertEquals(List.of(1, 2, 3), hyType.bitsPerInchOfItsSheets());
   }

   @Test
   void itTakesThePrintedSheetsWithTheRoomLockedAndLeavesItUnlocked() {
      final Rig rig   = new Rig();
      final int locks = rig.lock.locks;
      rig.commands.printedSheets(ONLY);
      assertEquals(locks + 1, rig.lock.locks);
      assertFalse(rig.lock.isLocked());
   }

   @Test
   void inARoomOfSeveralAltosItTakesThePrintedSheetsOfTheAltoItIsAskedFor() {
      final RoomClock                  clock    = new RoomClock(new MillisClockFake());
      final Room                       room     = RoomJSON.read("two.json", TWO);
      final InterimMachine_JavaDesktop left     = new InterimMachine_JavaDesktop(clock, "Left");
      final InterimMachine_JavaDesktop right    = new InterimMachine_JavaDesktop(clock, "Right");
      left.showIn(new NoAltoView_JavaDesktop(), XmsmallResources.altoIIXMSession(left));
      right.showIn(new NoAltoView_JavaDesktop(), XmsmallResources.altoIIXMSession(right));
      final RunningRoom                running  = new RunningRoom(room, List.of(left, right), new NoAudioSink(), clock, new RoomLockSpy(), new RoomRunnerSpy());
      final RoomCommands_JavaDesktop   commands = new RunningRoomCommands_JavaDesktop(room, List.of(left, right), running, new RoomLockSpy());
      right.session().putBackInPrintTray(BlankSheet.at(7));
      assertEquals(List.of(), commands.printedSheets(ONLY));
      assertEquals(List.of(7), commands.printedSheets(RIGHT).stream().map(PrintedPage::bitsPerInch).toList());
   }

}
