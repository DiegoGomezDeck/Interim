package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.dover.*;
import com.consultar.interim.host.activity.*;
import com.consultar.interim.host.session.*;

class InterimMachineTest {

   private static final int    FIRST_DPI   = 300;
   private static final int    SECOND_DPI  = 350;
   private static final double NOON_MILLIS = 43200000;

   private static class NoonClock implements MillisClock {

      @Override
      public void dispose() {
      }

      @Override
      public double nowMillis() {
         return NOON_MILLIS;
      }

   }

   private static class InterimMachineSpy extends InterimMachine {

      final List<String> shown = new ArrayList<>();

      InterimMachineSpy() {
         super(new NoonClock());
      }

      @Override
      public void showFrame() {
      }

      @Override
      public void showSpeed(final Speed speed) {
      }

      @Override
      public void showActivity(final AltoHardwareActivity activity, final boolean halted) {
      }

      @Override
      public void showHalt(final String reason, final long cycles) {
      }

      @Override
      public void showPower(final boolean on) {
         shown.add(on ? "power on" : "power off");
      }

      @Override
      public void showSheet(final int number, final PrintedPage sheet) {
         shown.add("sheet " + number + " at " + sheet.bitsPerInch());
      }

   }

   private final InterimMachineSpy machine = new InterimMachineSpy();

   private static PrintedPage sheetAt(final int bitsPerInch) {
      final PrintedPage sheet = new PrintedPage();
      sheet.setBitsPerInch(bitsPerInch);
      return sheet;
   }

   @Test
   void itShowsItsPowerThenTheSheetsThatItsAltoStartsWithInOrder() {
      final InterimSession session = XmsmallResources.altoIIXMSession(machine);
      session.putBackInPrintTray(sheetAt(FIRST_DPI));
      session.putBackInPrintTray(sheetAt(SECOND_DPI));
      machine.showWhatItStartsWith(session);
      assertEquals(List.of("power on", "sheet 1 at 300", "sheet 2 at 350"), machine.shown);
   }

   @Test
   void itShowsOnlyItsPowerWhenItsAltoStartsWithNoSheets() {
      machine.showWhatItStartsWith(XmsmallResources.altoIIXMSession(machine));
      assertEquals(List.of("power on"), machine.shown);
   }

   @Test
   void itShowsOnlyTheLastSheetOfTheTrayWhenAPageIsPrinted() {
      final PrintTray tray = new PrintTray(machine);
      tray.pagePrinted(sheetAt(FIRST_DPI));
      tray.pagePrinted(sheetAt(SECOND_DPI));
      assertEquals(List.of("sheet 1 at 300", "sheet 2 at 350"), machine.shown);
   }

   @Test
   void itTellsTheTimeOfTheClockItIsGiven() {
      assertEquals(NOON_MILLIS, machine.nowMillis());
   }

}
