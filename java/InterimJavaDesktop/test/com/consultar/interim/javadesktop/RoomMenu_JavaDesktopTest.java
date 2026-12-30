package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.util.*;
import javax.swing.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.shared.*;

class RoomMenu_JavaDesktopTest {

   private static final int    PAUSE  = 0;
   private static final int    POWER  = 1;
   private static final int    SHEETS = 2;
   private static final int    SHOWN  = 0;
   private static final int    SECOND = 1;
   private static final String TWO    = """
         {"name": "Two", "machines": [
           {"label": "Left", "hostAddress": "101", "drive0": null},
           {"label": "Right", "hostAddress": "102", "printer": "dover", "drive0": null}]}""";

   private final RoomCommandsSpy          commands  = new RoomCommandsSpy();
   private final SnapshotCommandsSpy      snapshots = new SnapshotCommandsSpy();
   private final RoomControlsViewSpy      view      = new RoomControlsViewSpy();
   private final DocumentViewerFake       viewer    = new DocumentViewerFake();
   private final RoomControls_JavaDesktop controls  = controlsOf("xmsmall");
   private final RoomMenu_JavaDesktop     menu      = new RoomMenu_JavaDesktop(controls);

   private RoomControls_JavaDesktop controlsOf(final String run) {
      return new RoomControls_JavaDesktop(new Room(XmsmallResources.committedRun(run)), commands, snapshots, viewer);
   }

   private static List<String> textsOf(final RoomMenu_JavaDesktop menu) {
      final List<String> texts = new ArrayList<>();
      for (int item = 0; item < menu.menu().getItemCount(); item++) {
         if (menu.menu().getItem(item) != null) {
            texts.add(menu.menu().getItem(item).getText());
         }
      }
      return texts;
   }

   private RoomMenu_JavaDesktop menuOf(final String run) {
      return new RoomMenu_JavaDesktop(controlsOf(run));
   }

   private RoomMenu_JavaDesktop menuOfTwo() {
      return new RoomMenu_JavaDesktop(new RoomControls_JavaDesktop(RoomJSON.read("two.json", TWO), commands, snapshots, viewer));
   }

   @BeforeEach
   void showTheControls() {
      controls.showIn(view);
      menu.showMachine(SHOWN, true);
   }

   @AfterEach
   void deleteTheOpenedFiles() throws IOException {
      WrittenSheets.delete(viewer.opened);
   }

   @Test
   void theRoomMenuOffersToPauseAndToPowerTheAltoOff() {
      assertEquals("Room", menu.menu().getText());
      assertEquals("Pause", menu.menu().getItem(PAUSE).getText());
      assertEquals("Power off…", menu.menu().getItem(POWER).getText());
   }

   @Test
   void pausedItOffersToResumeAndRunningToPauseAgain() {
      menu.showPaused(true);
      assertEquals("Resume", menu.menu().getItem(PAUSE).getText());
      menu.showPaused(false);
      assertEquals("Pause", menu.menu().getItem(PAUSE).getText());
   }

   @Test
   void withTheAltoOffItOffersToPowerItOn() {
      menu.showMachine(SHOWN, false);
      assertEquals("Power on", menu.menu().getItem(POWER).getText());
      menu.showMachine(SHOWN, true);
      assertEquals("Power off…", menu.menu().getItem(POWER).getText());
   }

   @Test
   void itPowersTheAltoItShows() {
      menu.showMachine(SECOND, false);
      menu.menu().getItem(POWER).doClick();
      assertEquals(List.of("power on 1"), commands.commands);
   }

   @Test
   void inTheOverviewNoAltoIsShownToPower() {
      menu.showOverview();
      assertFalse(menu.menu().getItem(POWER).isEnabled());
      menu.showMachine(SECOND, true);
      assertTrue(menu.menu().getItem(POWER).isEnabled());
   }

   @Test
   void choosingPauseAsksTheControlsToPauseOrResume() {
      menu.menu().getItem(PAUSE).doClick();
      assertEquals(List.of("pause"), commands.commands);
   }

   @Test
   void choosingPowerOffAsksBeforeTheAltoIsOffAndPowerOnPowersItOnAtOnce() {
      menu.menu().getItem(POWER).doClick();
      assertEquals(1, view.questions.size());
      assertEquals(List.of(), commands.commands);
      menu.showMachine(SHOWN, false);
      menu.menu().getItem(POWER).doClick();
      assertEquals(List.of("power on 0"), commands.commands);
   }

   @Test
   void onlyAnAltoWithAPrinterHasItsPrintedSheetsInTheMenu() {
      assertEquals(List.of("Pause", "Power off…", "Save snapshot…"), textsOf(menu));
      assertEquals("Printed sheets", menuOf("spruce-print").menu().getItem(SHEETS).getText());
      assertEquals("Printed sheets", menuOf("gypsy").menu().getItem(SHEETS).getText());
   }

   @Test
   void thePrintedSheetsWaitForTheFirstSheetAndThenSayHowManyThereAre() {
      final RoomMenu_JavaDesktop printing = menuOf("spruce-print");
      assertFalse(printing.menu().getItem(SHEETS).isEnabled());
      printing.showSheets(1);
      assertTrue(printing.menu().getItem(SHEETS).isEnabled());
      assertEquals("Open 1 printed sheet", printing.menu().getItem(SHEETS).getText());
      printing.showSheets(2);
      assertEquals("Open 2 printed sheets", printing.menu().getItem(SHEETS).getText());
   }

   @Test
   void choosingThePrintedSheetsOpensTheirPDF() {
      final RoomMenu_JavaDesktop printing = menuOf("spruce-print");
      commands.sheets = List.of(BlankSheet.printed());
      printing.showSheets(1);
      printing.menu().getItem(SHEETS).doClick();
      assertEquals("spruce-print.pdf", viewer.opened.get(0).getFileName().toString());
   }

   @Test
   void inARoomWhereAnAltoPrintsThePrintedSheetsAreThoseOfTheAltoItShows() {
      final RoomMenu_JavaDesktop two = menuOfTwo();
      commands.sheets = List.of(BlankSheet.printed(), BlankSheet.printed());
      two.showMachine(SECOND, true);
      two.showSheets(2);
      assertEquals("Open 2 printed sheets", two.menu().getItem(SHEETS).getText());
      two.menu().getItem(SHEETS).doClick();
      assertEquals(List.of("printed sheets 1"), commands.commands);
   }

   @Test
   void showingAnotherAltoOrTheOverviewTheMenuWaitsAgainForItsSheets() {
      final RoomMenu_JavaDesktop two = menuOfTwo();
      two.showMachine(SECOND, true);
      two.showSheets(2);
      two.showMachine(SHOWN, true);
      assertFalse(two.menu().getItem(SHEETS).isEnabled());
      assertEquals("Printed sheets", two.menu().getItem(SHEETS).getText());
      two.showMachine(SECOND, true);
      two.showSheets(2);
      two.showOverview();
      assertFalse(two.menu().getItem(SHEETS).isEnabled());
      assertEquals("Printed sheets", two.menu().getItem(SHEETS).getText());
   }

   @Test
   void itOffersTheLobbyLastAndOnlyOnceItIsToldHowToAskForIt() {
      final int          before = menu.menu().getItemCount();
      final List<String> asked  = new ArrayList<>();
      menu.offerTheLobby(() -> asked.add("lobby"));
      final JMenuItem last = menu.menu().getItem(menu.menu().getItemCount() - 1);
      assertEquals(4, before);
      assertEquals("Back to the Lobby…", last.getText());
      last.doClick();
      assertEquals(List.of("lobby"), asked);
   }

   @Test
   void afterWhatItDoesWithTheAltosItOffersToSaveASnapshotOfTheWholeRoom() {
      final JMenuItem save = menu.menu().getItem(3);
      assertEquals("Save snapshot…", save.getText());
      save.doClick();
      assertEquals(List.of("take"), snapshots.calls);
      assertEquals(List.of(SnapshotCommandsSpy.PROPOSAL), view.proposals);
   }

}
