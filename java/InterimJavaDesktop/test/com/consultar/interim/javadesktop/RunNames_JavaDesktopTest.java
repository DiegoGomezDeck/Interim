package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.nio.charset.*;
import java.nio.file.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.shared.*;

class RunNames_JavaDesktopTest {

   @TempDir
   Path folder;

   private RunNames_JavaDesktop runs() {
      return new RunNames_JavaDesktop(new RunFolderFiles_JavaDesktop(folder.toString()));
   }

   @Test
   void theRunOfANameIsReadFromTheJSONFileOfThatName() throws IOException {
      Files.write(folder.resolve("games.json"), "{\"drive0\": \"games.dsk\", \"controlRAM\": \"3K\"}".getBytes(StandardCharsets.UTF_8));
      final Run run = runs().run("games");
      assertEquals("games.json", run.file());
      assertEquals("games.dsk", run.drive0());
      assertEquals("3K", run.controlRAM());
   }

   @Test
   void aNameWithNoRunIsAnErrorThatSaysWhichFileIsMissing() {
      final RuntimeException error = assertThrows(RuntimeException.class, () -> runs().run("gone"));
      assertEquals("no run file " + folder + "/gone.json", error.getMessage());
   }

}
