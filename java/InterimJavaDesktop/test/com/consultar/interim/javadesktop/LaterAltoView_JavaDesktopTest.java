package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import org.junit.jupiter.api.*;

class LaterAltoView_JavaDesktopTest {

   private final LaterAltoView_JavaDesktop later = new LaterAltoView_JavaDesktop();
   private final AltoViewSpy               view  = new AltoViewSpy();

   @Test
   void beforeItIsGivenAViewItShowsNothing() {
      later.showFrame();
      later.showTitle("Interim: 101");
      later.showPower(false);
      assertEquals(0, view.frames);
   }

   @Test
   void theViewItIsGivenGetsTheLastTitleAndPowerAndTheScreen() {
      later.showTitle("Interim: 101");
      later.showTitle("Interim: 101 · off");
      later.showPower(false);
      later.showIn(view);
      assertEquals(List.of("Interim: 101 · off"), view.titles);
      assertEquals(List.of(false), view.powers);
      assertEquals(1, view.frames);
   }

   @Test
   void aViewGivenBeforeAnyTitleGetsNoTitleAndAnAltoThatIsOn() {
      later.showIn(view);
      assertEquals(List.of(), view.titles);
      assertEquals(List.of(true), view.powers);
   }

   @Test
   void onceItHasAViewItPassesEverythingOn() {
      later.showIn(view);
      later.showFrame();
      later.showTitle("Interim: 102");
      later.showPower(false);
      later.showSpeed(AltoTitle_JavaDesktopTest.speedAt(1));
      later.showHalt("a breakpoint", 1);
      assertEquals(1, view.speeds);
      assertEquals("a breakpoint at 1", view.halt);
      assertEquals(2, view.frames);
      assertEquals(List.of("Interim: 102"), view.titles);
      assertEquals(List.of(true, false), view.powers);
   }

   @Test
   void theViewItIsGivenIsToldTheSheetsAlreadyPrintedAndThenEachNewOne() {
      later.showSheets(2);
      later.showIn(view);
      assertEquals(2, view.sheets);
      later.showSheets(3);
      assertEquals(3, view.sheets);
   }

   @Test
   void aViewGivenBeforeAnySheetIsToldOfNone() {
      final AltoViewSpy told = new AltoViewSpy() {

         @Override
         public void showSheets(final int sheets) {
            fail("told of " + sheets + " sheets");
         }

      };
      later.showIn(told);
   }

}
