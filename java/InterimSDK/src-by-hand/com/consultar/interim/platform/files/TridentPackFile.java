package com.consultar.interim.platform.files;

import java.io.*;
import java.nio.file.*;
import java.util.*;
import java.util.zip.*;
import com.consultar.interim.disk.*;
import com.consultar.interim.host.session.*;
import com.consultar.interim.trident.*;

public class TridentPackFile implements PackImage {

   private static final int BYTE        = 0xFF;
   private static final int BYTE_BITS   = 8;
   private static final int WORD_BYTES  = 2;
   private static final int GZIP_BYTES  = 2;
   private static final int GZIP_MAGIC0 = 0x1F;
   private static final int GZIP_MAGIC1 = 0x8B;
   private static final int DATA_OFFSET = TridentPackLayout.SKIPPED_BYTES + TridentPackLayout.HEADER_AND_LABEL_BYTES;

   private final PackGeometry _geometry;
   private final byte[]       _headersAndLabels;
   private final byte[][]     _data;

   public TridentPackFile(final PackGeometry geometry) {
      _geometry         = geometry;
      _headersAndLabels = new byte[headerAndLabelOffset(geometry.sectorCount())];
      _data             = new byte[geometry.sectorCount()][];
   }

   public TridentPackFile(final String path) {
      this(TridentPackGeometry.of(path));
      try (InputStream image = uncompressed(new BufferedInputStream(Files.newInputStream(Paths.get(path))))) {
         readImage(image, path);
      }
      catch (final IOException unreadable) {
         throw new IllegalStateException("no Trident pack image file " + path, unreadable);
      }
   }

   public TridentPackFile(final PackGeometry geometry, final Inflater image, final String name) {
      this(geometry);
      try {
         readImage(image.stream(), name);
      }
      catch (final IOException damaged) {
         throw new IllegalStateException("the compressed bytes are damaged", damaged);
      }
   }

   private static InputStream uncompressed(final BufferedInputStream image) throws IOException {
      image.mark(GZIP_BYTES);
      final boolean compressed = image.read() == GZIP_MAGIC0 && image.read() == GZIP_MAGIC1;
      image.reset();
      return compressed ? new GZIPInputStream(image) : image;
   }

   private void readImage(final InputStream image, final String name) throws IOException {
      final long read     = readSectorsOf(image) + image.transferTo(OutputStream.nullOutputStream());
      final int  expected = TridentPackLayout.imageBytes(_geometry);
      if (read != expected) {
         throw new IllegalStateException("Trident pack image " + name + " holds " + read + " bytes, not the " + expected + " of its geometry");
      }
   }

   private long readSectorsOf(final InputStream image) throws IOException {
      final byte[] bytes = new byte[TridentPackLayout.SECTOR_BYTES];
      long         read  = 0;
      for (int sector = 0; sector < _geometry.sectorCount(); sector++) {
         final int count = image.readNBytes(bytes, 0, bytes.length);
         read += count;
         if (count < bytes.length) {
            return read;
         }
         replace(sector, bytes);
      }
      return read;
   }

   private void replace(final int sector, final byte[] image) {
      System.arraycopy(image, TridentPackLayout.SKIPPED_BYTES, _headersAndLabels, headerAndLabelOffset(sector), TridentPackLayout.HEADER_AND_LABEL_BYTES);
      _data[sector] = hasData(image) ? Arrays.copyOfRange(image, DATA_OFFSET, DATA_OFFSET + TridentPackLayout.DATA_BYTES) : null;
   }

   private static boolean hasData(final byte[] image) {
      for (int index = DATA_OFFSET; index < DATA_OFFSET + TridentPackLayout.DATA_BYTES; index++) {
         if (image[index] != 0) {
            return true;
         }
      }
      return false;
   }

   private static short wordAt(final byte[] bytes, final int low) {
      return (short) ((bytes[low] & BYTE) | ((bytes[low + 1] & BYTE) << BYTE_BITS));
   }

   private static void storeWord(final byte[] bytes, final int low, final short value) {
      bytes[low]     = (byte) value;
      bytes[low + 1] = (byte) (value >> BYTE_BITS);
   }

   private static int headerAndLabelOffset(final int sector) {
      return sector * TridentPackLayout.HEADER_AND_LABEL_BYTES;
   }

   private static int headerAndLabelOffset(final int sector, final DiskRecord record, final int word) {
      return headerAndLabelOffset(sector) + TridentPackLayout.offsetInSectorOf(record, word) - TridentPackLayout.SKIPPED_BYTES;
   }

   private byte[] bytesOf(final int sector) {
      final byte[] image = new byte[TridentPackLayout.SECTOR_BYTES];
      System.arraycopy(_headersAndLabels, headerAndLabelOffset(sector), image, TridentPackLayout.SKIPPED_BYTES, TridentPackLayout.HEADER_AND_LABEL_BYTES);
      if (_data[sector] != null) {
         System.arraycopy(_data[sector], 0, image, DATA_OFFSET, TridentPackLayout.DATA_BYTES);
      }
      return image;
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
      final int index = _geometry.sectorIndex(cylinder, head, sector);
      if (record != DiskRecord.DATA) {
         return wordAt(_headersAndLabels, headerAndLabelOffset(index, record, word));
      }
      final byte[] data = _data[index];
      return data == null ? 0 : wordAt(data, WORD_BYTES * word);
   }

   @Override
   public final void write(final int cylinder, final int head, final int sector, final DiskRecord record, final int word, final short value) {
      final int index = _geometry.sectorIndex(cylinder, head, sector);
      if (record != DiskRecord.DATA) {
         storeWord(_headersAndLabels, headerAndLabelOffset(index, record, word), value);
         return;
      }
      if (_data[index] == null && value == 0) {
         return;
      }
      if (_data[index] == null) {
         _data[index] = new byte[TridentPackLayout.DATA_BYTES];
      }
      storeWord(_data[index], WORD_BYTES * word, value);
   }

   @Override
   public final List<Byte> imageOf(final int sector) {
      return Bytes.listOf(bytesOf(sector));
   }

   @Override
   public final void replace(final int sector, final List<Byte> image) {
      replace(sector, Bytes.arrayOf(image));
   }

   public final void addTo(final Deflater deflater) {
      for (int sector = 0; sector < _geometry.sectorCount(); sector++) {
         deflater.add(bytesOf(sector));
      }
   }

   public final long heldBytes() {
      long held = _headersAndLabels.length;
      for (final byte[] data : _data) {
         held += data == null ? 0 : data.length;
      }
      return held;
   }

}
