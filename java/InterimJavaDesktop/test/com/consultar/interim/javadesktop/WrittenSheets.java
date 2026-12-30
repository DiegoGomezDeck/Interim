package com.consultar.interim.javadesktop;

import java.io.*;
import java.nio.file.*;
import java.util.*;

class WrittenSheets {

   static void delete(final List<Path> files) throws IOException {
      for (final Path file : files) {
         Files.delete(file);
         Files.delete(file.getParent());
      }
   }

}
