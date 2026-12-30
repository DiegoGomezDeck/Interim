package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.nio.charset.*;
import java.nio.file.*;
import java.util.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.host.help.*;
import com.consultar.interim.shared.*;

class RunFolderFiles_JavaDesktopTest {

   @TempDir
   Path folder;

   private void write(final String fileName, final String text) throws IOException {
      Files.write(folder.resolve(fileName), text.getBytes(StandardCharsets.UTF_8));
   }

   @Test
   void namesTheFilesOfItsFolderNotItsSubfolders() throws IOException {
      write("games.json", "{}");
      write("index.json", "[]");
      Files.createDirectories(folder.resolve("screenshots"));
      final List<String> fileNames = new ArrayList<>(new RunFolderFiles_JavaDesktop(folder.toString()).fileNames());
      Collections.sort(fileNames);
      assertEquals(List.of("games.json", "index.json"), fileNames);
   }

   @Test
   void readsTheTextOfAFileOfItsFolder() throws IOException {
      write("games.json", "{\"drive0\": null, \"name\": \"Señor\"}\n");
      assertEquals("{\"drive0\": null, \"name\": \"Señor\"}\n", new RunFolderFiles_JavaDesktop(folder.toString()).text("games.json"));
   }

   @Test
   void refusesAFileItDoesNotHave() {
      final RuntimeException error = assertThrows(RuntimeException.class, () -> new RunFolderFiles_JavaDesktop(folder.toString()).text("gone.json"));
      assertEquals("no run file " + folder + "/gone.json", error.getMessage());
   }

   @Test
   void aMissingFileIsTheIllegalStateThatTheConvertedHelpPageCatchesAsTheRuntimeErrorOfItsCpp() throws IOException {
      assertThrows(IllegalStateException.class, () -> new RunFolderFiles_JavaDesktop(folder.toString()).text("gone.json"));
      Files.createDirectories(folder.resolve("shared"));
      final Room room = new Room(XmsmallResources.committedRun("xmsmall"));
      assertTrue(new HelpPage(new RunFolderFiles_JavaDesktop(folder.toString())).of(room, "runs/xmsmall.json").contains("<body"));
   }

   @Test
   void refusesAFolderThatIsNotThere() {
      final RuntimeException error = assertThrows(RuntimeException.class, () -> new RunFolderFiles_JavaDesktop(folder + "/runs").fileNames());
      assertEquals("no run folder " + folder + "/runs", error.getMessage());
   }

}
