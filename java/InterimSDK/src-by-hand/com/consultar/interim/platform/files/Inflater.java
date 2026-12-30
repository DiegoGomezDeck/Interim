package com.consultar.interim.platform.files;

import java.io.*;
import java.util.*;
import java.util.zip.*;

public class Inflater {

   private final InputStream _stream;

   public Inflater(final List<Byte> compressed) {
      _stream = new InflaterInputStream(new ByteArrayInputStream(Bytes.arrayOf(compressed)));
   }

   final InputStream stream() {
      return _stream;
   }

   public static List<Byte> inflated(final List<Byte> compressed) {
      try (InputStream stream = new Inflater(compressed).stream()) {
         return Bytes.listOf(stream.readAllBytes());
      }
      catch (final IOException damaged) {
         throw new IllegalStateException("the compressed bytes are damaged", damaged);
      }
   }

   public void dispose() {
   }

}
