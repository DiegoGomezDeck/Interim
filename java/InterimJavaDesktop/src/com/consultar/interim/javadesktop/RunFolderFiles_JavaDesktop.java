package com.consultar.interim.javadesktop;

import java.io.*;
import java.nio.charset.*;
import java.nio.file.*;
import java.util.*;
import java.util.stream.*;
import com.consultar.interim.shared.*;

public class RunFolderFiles_JavaDesktop implements RunFolder {

   private final String _folder;

   public RunFolderFiles_JavaDesktop(final String folder) {
      _folder = folder;
   }

   @Override
   public void dispose() {
   }

   @Override
   public List<String> fileNames() {
      try (Stream<Path> entries = Files.list(Paths.get(_folder))) {
         return entries.filter(Files::isRegularFile).map(entry -> entry.getFileName().toString()).collect(Collectors.toList());
      }
      catch (final IOException unlisted) {
         throw new IllegalStateException("no run folder " + _folder, unlisted);
      }
   }

   @Override
   public String text(final String fileName) {
      final String path = _folder + "/" + fileName;
      try {
         return new String(Files.readAllBytes(Paths.get(path)), StandardCharsets.UTF_8);
      }
      catch (final IOException missing) {
         throw new IllegalStateException("no run file " + path, missing);
      }
   }

}
