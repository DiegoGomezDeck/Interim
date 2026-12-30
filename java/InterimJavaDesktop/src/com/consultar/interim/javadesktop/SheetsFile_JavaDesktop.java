package com.consultar.interim.javadesktop;

import java.io.*;
import java.nio.file.*;
import java.util.*;
import com.consultar.interim.dover.*;
import com.consultar.interim.host.printing.*;
import com.consultar.interim.shared.*;

public class SheetsFile_JavaDesktop {

   private static final String FOLDER    = "interim-sheets";
   private static final String EXTENSION = "\\.[^.]*$";
   private static final String PDF       = ".pdf";

   private static String nameOf(final Run run) {
      return run.file().replaceFirst(EXTENSION, "") + PDF;
   }

   private static void write(final List<PrintedPage> sheets, final Path file) throws IOException {
      try (OutputStream stream = new BufferedOutputStream(Files.newOutputStream(file))) {
         SheetsPDF.write(sheets, new StreamByteSink_JavaDesktop(stream));
      }
   }

   public static Path of(final Run run, final List<PrintedPage> sheets) {
      try {
         final Path file = Files.createTempDirectory(FOLDER).resolve(nameOf(run));
         write(sheets, file);
         return file;
      }
      catch (final IOException unwritten) {
         throw new UncheckedIOException("no PDF of the sheets of " + run.name(), unwritten);
      }
   }

}
