package com.consultar.interim.javadesktop;

import java.time.*;
import java.time.format.*;

public class SnapshotProposal_JavaDesktop {

   private static final DateTimeFormatter MINUTE    = DateTimeFormatter.ofPattern("-yyyy-MM-dd HH.mm");
   private static final String            SEPARATOR = "/";
   private static final String            EXTENSION = ".";

   public static String of(final String demo, final LocalDateTime at) {
      return stemOf(demo.substring(demo.lastIndexOf(SEPARATOR) + 1)) + MINUTE.format(at);
   }

   private static String stemOf(final String file) {
      final int extension = file.lastIndexOf(EXTENSION);
      return extension > 0 ? file.substring(0, extension) : file;
   }

}
