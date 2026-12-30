package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.nio.file.*;
import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.dover.*;
import com.consultar.interim.shared.*;

class SheetsFile_JavaDesktopTest {

   private final Run               run    = XmsmallResources.committedRun("spruce-print");
   private final List<PrintedPage> sheets = List.of(BlankSheet.printed(), BlankSheet.printed());
   private final List<Path>        files  = new ArrayList<>();

   private Path written() {
      final Path file = SheetsFile_JavaDesktop.of(run, sheets);
      files.add(file);
      return file;
   }

   @AfterEach
   void deleteTheFiles() throws IOException {
      WrittenSheets.delete(files);
   }

   @Test
   void itIsThePDFOfAllTheSheetsWithTheNameOfTheRunAsOnIOSAndTheWeb() throws IOException {
      final Path file = written();
      assertEquals("spruce-print.pdf", file.getFileName().toString());
      assertArrayEquals(SheetsPDFBytes.of(sheets), Files.readAllBytes(file));
   }

   @Test
   void eachTimeItIsAnotherFileSoThatAViewerKeepsTheOneItHasOpen() {
      assertNotEquals(written(), written());
   }

}
