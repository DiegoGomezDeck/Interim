package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.nio.file.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.platform.files.*;
import com.consultar.interim.shared.*;

class LocalResourceFilesTest {

   @TempDir
   Path folder;

   private final ResourceFiles files = new LocalResourceFiles();

   @Test
   void aFileOfTheDiskExists() throws IOException {
      final Path pack = Files.createFile(folder.resolve("games.dsk"));
      assertTrue(files.exists(pack.toString()));
   }

   @Test
   void aFileThatIsNotOnTheDiskDoesNotExist() {
      assertFalse(files.exists(folder.resolve("gone.dsk").toString()));
   }

   @Test
   void aFolderIsNotAFile() {
      assertFalse(files.exists(folder.toString()));
   }

}
