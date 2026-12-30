package com.consultar.interim.platform.snapshots;

import java.io.*;
import java.nio.file.*;
import java.util.*;
import com.consultar.interim.platform.files.*;

public class SnapshotBytes {

   private SnapshotBytes() {
   }

   public static List<Byte> readFrom(final String path) {
      try {
         return Bytes.listOf(Files.readAllBytes(Paths.get(path)));
      }
      catch (final IOException missing) {
         throw new IllegalStateException("no snapshot file " + path, missing);
      }
   }

   public static void writeTo(final String path, final List<Byte> bytes) {
      try {
         Files.write(Paths.get(path), Bytes.arrayOf(bytes));
      }
      catch (final IOException unwritable) {
         throw new IllegalStateException("cannot write the snapshot " + path, unwritable);
      }
   }

}
