package com.consultar.interim.platform.files;

import java.io.*;
import java.util.*;
import java.util.zip.*;

public class Deflater {

   private final ByteArrayOutputStream _compressed = new ByteArrayOutputStream();
   private final DeflaterOutputStream  _stream     = new DeflaterOutputStream(_compressed);

   public final void add(final List<Byte> bytes) {
      add(Bytes.arrayOf(bytes));
   }

   final void add(final byte[] bytes) {
      try {
         _stream.write(bytes);
      }
      catch (final IOException impossible) {
         throw new UncheckedIOException(impossible);
      }
   }

   public final List<Byte> finish() {
      try {
         _stream.close();
      }
      catch (final IOException impossible) {
         throw new UncheckedIOException(impossible);
      }
      return Bytes.listOf(_compressed.toByteArray());
   }

   public static List<Byte> compressed(final List<Byte> bytes) {
      final Deflater deflater = new Deflater();
      deflater.add(bytes);
      return deflater.finish();
   }

   public void dispose() {
   }

}
