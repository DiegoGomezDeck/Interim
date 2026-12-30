package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.nio.file.*;
import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.host.help.*;
import com.consultar.interim.platform.snapshots.*;
import com.consultar.interim.shared.*;

class RoomControls_JavaDesktopTest {

   private static final String TWO = """
         {"name": "Two", "machines": [
           {"label": "Left", "hostAddress": "101", "drive0": null},
           {"label": "Right", "hostAddress": "102", "printer": "dover", "drive0": null}]}""";

   private static final int RIGHT = 1;

   private final RoomCommandsSpy          commands  = new RoomCommandsSpy();
   private final SnapshotCommandsSpy      snapshots = new SnapshotCommandsSpy();
   private final RoomControlsViewSpy      view      = new RoomControlsViewSpy();
   private final DocumentViewerFake       viewer    = new DocumentViewerFake();
   private final RoomControls_JavaDesktop controls  = new RoomControls_JavaDesktop(RoomJSON.read("two.json", TWO), commands, snapshots, viewer);

   @BeforeEach
   void showTheControls() {
      controls.showIn(view);
   }

   @AfterEach
   void deleteTheOpenedFiles() throws IOException {
      WrittenSheets.delete(viewer.opened);
   }

   @Test
   void itShowsItsViewThatTheRoomRunsAtFirst() {
      assertEquals(List.of(false), view.paused);
   }

   @Test
   void askedToPauseOrResumeItPausesARunningRoomAndResumesAPausedOneAndShowsWhichItIs() {
      controls.pauseOrResume();
      controls.pauseOrResume();
      assertEquals(List.of("pause", "resume"), commands.commands);
      assertEquals(List.of(false, true, false), view.paused);
   }

   @Test
   void itPowersAnAltoOnAtOnce() {
      controls.askForPower(true, RIGHT);
      assertEquals(List.of("power on 1"), commands.commands);
   }

   @Test
   void itPowersAnAltoOffOnlyOnceItsViewHasAskedWithTheWordsOfTheSharedPowerOffQuestion() {
      controls.askForPower(false, RIGHT);
      assertEquals(List.of(), commands.commands);
      assertEquals(List.of("Power off Right? / Whatever it has in memory is lost. Its disks stay as they are. / Power off"), view.questions);
      view.confirm();
      assertEquals(List.of("power off 1"), commands.commands);
   }

   @Test
   void itOpensThePDFOfAllTheSheetsOfAnAltoInTheViewer() throws IOException {
      commands.sheets = List.of(BlankSheet.printed(), BlankSheet.printed());
      controls.openSheets(RIGHT);
      assertEquals(List.of("printed sheets 1"), commands.commands);
      assertEquals(1, viewer.opened.size());
      assertArrayEquals(SheetsPDFBytes.of(commands.sheets), Files.readAllBytes(viewer.opened.get(0)));
      assertEquals(List.of(), view.unopened);
   }

   @Test
   void withNoViewerForThePDFItsViewTellsWhereTheFileIs() {
      viewer.isThere  = false;
      commands.sheets = List.of(BlankSheet.printed());
      controls.openSheets(RIGHT);
      assertEquals(1, view.unopened.size());
      assertEquals(viewer.opened, view.unopened);
   }

   @Test
   void itGoesBackToTheLobbyOnlyOnceItsViewHasAskedWithTheWordsOfTheSharedQuestion() {
      final List<String> left = new ArrayList<>();
      controls.askForTheLobby(() -> left.add("left"));
      assertEquals(List.of("Back to the Lobby? / The Altos are switched off, and whatever they had in memory is lost. / Back to the Lobby"), view.questions);
      assertEquals(List.of(), left);
      view.confirm();
      assertEquals(List.of("left"), left);
   }

   @Test
   void aRoomWithAnAltoThatPrintsHasPrintedSheetsToShowAndARoomWithNoneHasNot() {
      assertTrue(controls.anyAltoPrints());
      assertFalse(new RoomControls_JavaDesktop(new Room(XmsmallResources.committedRun("xmsmall")), commands, snapshots, viewer).anyAltoPrints());
   }

   @Test
   void itGivesTheSheetsOfAnAltoForTheTrayOfItsCard() {
      commands.sheets = List.of(BlankSheet.printed());
      assertEquals(commands.sheets, controls.sheetsOf(RIGHT));
      assertEquals(List.of("printed sheets 1"), commands.commands);
   }

   @Test
   void askedToSaveASnapshotItTakesTheRoomAtOnceAndAsksItsViewWhereWithTheProposedName() {
      controls.askToSaveASnapshot();
      assertEquals(List.of("take"), snapshots.calls);
      assertEquals(List.of(SnapshotCommandsSpy.PROPOSAL), view.proposals);
   }

   @Test
   void theRoomAsItWasTakenIsSavedWhereTheViewChoseWithWhatItChose() {
      controls.askToSaveASnapshot();
      view.save("/saved/two.snapshot", new SnapshotContents(true, false, new SnapshotNotes()));
      assertEquals(List.of("take", "save /saved/two.snapshot"), snapshots.calls);
      assertSame(snapshots.taken, snapshots.saved.get(0));
      assertEquals(List.of(), view.told);
   }

   @Test
   void aRoomThatCannotBeTakenIsNotSavedAndItsViewSaysWhy() {
      snapshots.refusal = "the Alto 101 is halted";
      controls.askToSaveASnapshot();
      assertEquals(List.of(), view.proposals);
      assertEquals(List.of("Not saved: the Alto 101 is halted"), view.told);
   }

   @Test
   void aSnapshotThatCannotBeWrittenIsNotSavedAndItsViewSaysWhy() {
      snapshots.unwritten = "cannot write the snapshot /nowhere/two.snapshot";
      controls.askToSaveASnapshot();
      view.save("/nowhere/two.snapshot", new SnapshotContents(true, true, new SnapshotNotes()));
      assertEquals(List.of("Not saved: cannot write the snapshot /nowhere/two.snapshot"), view.told);
   }

}
