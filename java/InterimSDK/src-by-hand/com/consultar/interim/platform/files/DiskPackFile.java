package com.consultar.interim.platform.files;

import java.io.*;
import java.nio.file.*;
import java.util.*;
import com.consultar.interim.disk.*;

public class DiskPackFile implements PackImage {

   private static final int BYTE      = 0xFF;
   private static final int BYTE_BITS = 8;

   private final byte[]       _bytes;
   private final PackGeometry _geometry;

   private DiskPackFile(final byte[] bytes) {
      _bytes    = bytes;
      _geometry = DiabloPackLayout.geometryOf(bytes.length);
   }

   public DiskPackFile(final String path) {
      this(bytesOf(path));
   }

   public DiskPackFile(final List<Byte> image) {
      this(Bytes.arrayOf(image));
   }

   private static byte[] bytesOf(final String path) {
      final byte[] bytes = readAll(path);
      if (!DiabloPackLayout.isWholeCylinders(bytes.length)) {
         throw new IllegalStateException("disk pack image " + path + " holds " + bytes.length + " bytes, not one or more cylinders of " + DiabloPackLayout.CYLINDER_BYTES);
      }
      return bytes;
   }

   private static byte[] readAll(final String path) {
      try {
         return Files.readAllBytes(Paths.get(path));
      }
      catch (final IOException missing) {
         throw new IllegalStateException("no disk pack image file " + path, missing);
      }
   }

   private static int offsetOf(final int sector) {
      return sector * DiabloPackLayout.SECTOR_BYTES;
   }

   @Override
   public void dispose() {
   }

   @Override
   public final PackGeometry geometry() {
      return _geometry;
   }

   @Override
   public final short read(final int cylinder, final int head, final int sector, final DiskRecord record, final int word) {
      final int low = DiabloPackLayout.offsetOf(cylinder, head, sector, record, word);
      return (short) ((_bytes[low] & BYTE) | ((_bytes[low + 1] & BYTE) << BYTE_BITS));
   }

   @Override
   public final void write(final int cylinder, final int head, final int sector, final DiskRecord record, final int word, final short value) {
      final int low = DiabloPackLayout.offsetOf(cylinder, head, sector, record, word);
      _bytes[low]     = (byte) value;
      _bytes[low + 1] = (byte) (value >> BYTE_BITS);
   }

   @Override
   public final List<Byte> imageOf(final int sector) {
      return Bytes.listOf(Arrays.copyOfRange(_bytes, offsetOf(sector), offsetOf(sector + 1)));
   }

   @Override
   public final void replace(final int sector, final List<Byte> image) {
      System.arraycopy(Bytes.arrayOf(image), 0, _bytes, offsetOf(sector), image.size());
   }

   public final List<Byte> bytes() {
      return Bytes.listOf(_bytes);
   }

}
