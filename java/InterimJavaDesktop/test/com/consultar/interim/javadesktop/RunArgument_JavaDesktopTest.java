package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.nio.charset.*;
import java.nio.file.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.platform.snapshots.*;
import com.consultar.interim.shared.*;

class RunArgument_JavaDesktopTest {

   private static final String TWO_ALTOS = "{\"name\": \"Two\", \"machines\": [{\"label\": \"101\", \"drive0\": \"diag.dsk\", \"hostAddress\": \"101\"}, {\"label\": \"102\", \"drive0\": \"diag.dsk\", \"hostAddress\": \"102\"}]}";

   @TempDir
   Path resources;

   private void write(final String folder, final String file, final String json) throws IOException {
      Files.createDirectories(resources.resolve(folder));
      Files.write(resources.resolve(folder).resolve(file), json.getBytes(StandardCharsets.UTF_8));
   }

   @Test
   void aNameIsTheRunOfThatNameInTheRunsOfTheResourcesWithItsPacksInTheRestrictedFolder() throws IOException {
      write("runs", "games.json", "{\"drive0\": \"games/games.dsk\"}");
      final RunArgument_JavaDesktop argument = RunArgument_JavaDesktop.of("games", resources.toString());
      final Run                     run      = argument.room().machine(0).run();
      assertEquals(1, argument.room().size());
      assertEquals("games.json", run.file());
      assertEquals(resources + "/restricted", argument.restricted());
      assertEquals(resources + "/restricted/games/games.dsk", run.drive0In(argument.restricted()));
   }

   @Test
   void aNameWithNoRunIsTheRoomOfThatNameInTheRoomsOfTheResourcesWithEachOfItsAltos() throws IOException {
      write("runs", "games.json", "{\"drive0\": \"games/games.dsk\"}");
      write("rooms", "two.json", TWO_ALTOS);
      final RunArgument_JavaDesktop argument = RunArgument_JavaDesktop.of("two", resources.toString());
      assertEquals("Two", argument.room().name());
      assertEquals(2, argument.room().size());
      assertEquals("102", argument.room().machine(1).label());
      assertEquals(0102, argument.room().machine(1).run().hostAddress());
      assertEquals(resources + "/restricted", argument.restricted());
   }

   @Test
   void aNameOfARunIsThatRunEvenWhenARoomHasTheSameName() throws IOException {
      write("runs", "two.json", "{\"drive0\": \"games/games.dsk\"}");
      write("rooms", "two.json", TWO_ALTOS);
      assertEquals(1, RunArgument_JavaDesktop.of("two", resources.toString()).room().size());
   }

   @Test
   void aNameWithNeitherARunNorARoomIsAnErrorThatSaysWhereItWasLookedFor() throws IOException {
      write("runs", "games.json", "{\"drive0\": \"games/games.dsk\"}");
      final RuntimeException error = assertThrows(RuntimeException.class, () -> RunArgument_JavaDesktop.of("gone", resources.toString()));
      assertEquals("no run or room gone.json in " + resources + "/runs or " + resources + "/rooms", error.getMessage());
   }

   @Test
   void aDskFileIsThePackInDP0OfAnAltoIIXMWith1KOfControlRAM() {
      final RunArgument_JavaDesktop argument = RunArgument_JavaDesktop.of("/packs/games.dsk", resources.toString());
      final Run                     run      = argument.room().machine(0).run();
      assertEquals("/packs/games.dsk", run.drive0In(argument.restricted()));
      assertFalse(run.hasDrive1());
      assertEquals("Alto II XM", run.systemName());
      assertEquals("1K", run.controlRAM());
      assertTrue(run.startsByItself());
      assertEquals("games.dsk", run.name());
   }

   @Test
   void aDskFileWithNoFolderIsInTheWorkingFolder() {
      final RunArgument_JavaDesktop argument = RunArgument_JavaDesktop.of("games.dsk", resources.toString());
      assertEquals(Paths.get("games.dsk").toAbsolutePath().toString(), argument.room().machine(0).run().drive0In(argument.restricted()));
   }

   @Test
   void itNamesTheDemoWhoseHelpItHasAsIOSDoesForTheRunsAndTheRooms() throws IOException {
      write("runs", "games.json", "{\"drive0\": \"games/games.dsk\"}");
      write("rooms", "two.json", TWO_ALTOS);
      assertEquals("runs/games.json", RunArgument_JavaDesktop.of("games", resources.toString()).demo());
      assertEquals("rooms/two.json", RunArgument_JavaDesktop.of("two", resources.toString()).demo());
      assertEquals("runs/xmsmall.dsk", RunArgument_JavaDesktop.of(resources + "/xmsmall.dsk", resources.toString()).demo());
   }

   @Test
   void itCarriesTheFileOfItsDemoWithTheTextOfItsJSONForASnapshotToKeepItsRoom() throws IOException {
      write("runs", "games.json", "{\"drive0\": \"games/games.dsk\"}");
      write("rooms", "two.json", TWO_ALTOS);
      final RoomFile pack = RunArgument_JavaDesktop.of(resources + "/xmsmall.dsk", resources.toString()).file();
      assertEquals("runs/games.json", RunArgument_JavaDesktop.of("games", resources.toString()).file().demo());
      assertEquals("{\"drive0\": \"games/games.dsk\"}", RunArgument_JavaDesktop.of("games", resources.toString()).file().json());
      assertEquals(TWO_ALTOS, RunArgument_JavaDesktop.of("two", resources.toString()).file().json());
      assertEquals("runs/xmsmall.dsk", pack.demo());
      assertEquals("xmsmall.dsk", pack.room().machine(0).run().drive0());
   }

   @Test
   void aFileThatIsNotASnapshotIsRefusedWithTheReasonTheSnapshotGives() throws IOException {
      write("saved", "not.snapshot", "{}");
      final RuntimeException refused = assertThrows(IllegalStateException.class, () -> RunArgument_JavaDesktop.of(resources + "/saved/not.snapshot", resources.toString()));
      assertEquals("this is not a snapshot of Interim", refused.getMessage());
   }

}
