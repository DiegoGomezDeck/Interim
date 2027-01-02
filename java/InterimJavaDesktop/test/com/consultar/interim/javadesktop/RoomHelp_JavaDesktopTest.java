package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.nio.file.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.host.help.*;

class RoomHelp_JavaDesktopTest {

   private static final String RESOURCES = System.getProperty("interim.resources", "../../resources");

   private static RoomHelp_JavaDesktop helpOf(final String name) {
      return helpOf(RunArgument_JavaDesktop.of(name, RESOURCES));
   }

   private static RoomHelp_JavaDesktop helpOf(final RunArgument_JavaDesktop argument) {
      return new RoomHelp_JavaDesktop(new RunFolderFiles_JavaDesktop(RESOURCES + "/help"), argument);
   }

   private static String helpOfASnapshot(final Path folder, final SnapshotNotes notes) throws IOException {
      final String file = folder.resolve("typed by Ada.snapshot").toString();
      ReferenceSnapshot.savedIn(folder).withNotes(notes).writeTo(file);
      return helpOf(RunArgument_JavaDesktop.of(file, folder.toString())).ofTheRoom();
   }

   @Test
   void theHelpOfARoomWithTurnsLinksEachTurnForSwing() {
      final String help = helpOf("network-chat").ofTheRoom();
      assertTrue(help.startsWith("<html><body>"));
      assertTrue(help.contains("<a href=\"turn:0\">"));
      assertFalse(help.contains("<script"));
   }

   @Test
   void itsGuideKnowsTheTurnOfEachAlto() {
      final RoomHelp_JavaDesktop help = helpOf("network-chat");
      assertTrue(help.guide().guides(1));
      assertEquals(1, help.guide().machineOf(0));
      assertTrue(help.guide().steps(1).contains("data-typed"));
   }

   @Test
   void aRunWithNoPageOfHelpShowsTheHelpOfItsJSONAndGuidesNoAlto(@TempDir final Path noPages) {
      final RunArgument_JavaDesktop argument = RunArgument_JavaDesktop.of("xmsmall", RESOURCES);
      final RoomHelp_JavaDesktop    help     = new RoomHelp_JavaDesktop(new RunFolderFiles_JavaDesktop(noPages.toString()), argument);
      assertTrue(help.ofTheRoom().contains("<p>Type <code>resume xmsmall.boot</code> to start Smalltalk-76."));
      assertFalse(help.guide().guides(0));
   }

   @Test
   void itHasThePageOnUsingInterimAndTheDescriptionOfTheRoom() {
      assertTrue(helpOf("network-chat").usingInterim().length() > 100);
      assertTrue(helpOf("network-chat").description().contains("Packs and PROMs"));
   }

   @Test
   void theHelpOfASnapshotWithNotesStartsWithItsNameAndItsNotesAsOnIOS(@TempDir final Path folder) throws IOException {
      final String help = helpOfASnapshot(folder, new SnapshotNotes("Typed on the Alto", "Ada"));
      assertTrue(help.indexOf("typed by Ada") < help.indexOf("Typed on the Alto"));
      assertTrue(help.indexOf("typed by Ada") > 0);
   }

   @Test
   void theHelpOfASnapshotWithNoNotesIsTheHelpOfItsRoom(@TempDir final Path folder) throws IOException {
      assertFalse(helpOfASnapshot(folder, new SnapshotNotes()).contains("typed by Ada"));
   }

}
