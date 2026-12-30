package com.consultar.interim.platform.files;

import java.io.*;
import java.nio.file.*;
import java.util.*;
import com.consultar.interim.cpu.*;

public class PROMImageFiles implements PROMImages {

   private static final int BYTE = 0xFF;

   private final Path                _folder;
   private final Map<String, byte[]> _images = new HashMap<>();

   public PROMImageFiles(final String folder) {
      _folder = Paths.get(folder);
   }

   private byte[] image(final String prom) {
      return _images.computeIfAbsent(prom, this::bytesOf);
   }

   private byte[] bytesOf(final String prom) {
      final Path path = _folder.resolve(prom);
      try {
         return Files.readAllBytes(path);
      }
      catch (final IOException missing) {
         throw new IllegalStateException("no PROM image file " + path, missing);
      }
   }

   @Override
   public void dispose() {
   }

   @Override
   public final int size(final String prom) {
      return image(prom).length;
   }

   @Override
   public final int read(final String prom, final int address) {
      return image(prom)[address] & BYTE;
   }

}
