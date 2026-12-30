package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.nio.file.*;
import java.util.zip.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.disk.*;
import com.consultar.interim.platform.files.*;

class TridentPackFileTest {

   private static final int          SECTOR_BYTES           = 2074;
   private static final int          T80_IMAGE_BYTES        = 76063950;
   private static final int          T80_SECTORS            = 815 * 5 * 9;
   private static final int          T300_SECTORS           = 815 * 19 * 9;
   private static final int          HEADER_AND_LABEL_BYTES = 24;
   private static final int          DATA_BYTES             = 2048;
   private static final int          READS                  = 100000;
   private static final DiskRecord[] RECORDS                = DiskRecord.values();

   @TempDir
   Path folder;

   private static int sectorOffset(final int cylinder, final int head, final int sector) {
      return ((cylinder * 5 + head) * 9 + sector) * SECTOR_BYTES;
   }

   private String writeImage(final String name, final byte[] image) throws IOException {
      final Path file = folder.resolve(name);
      Files.write(file, image);
      return file.toString();
   }

   private String writeCompressedImage(final String name, final byte[] image) throws IOException {
      final Path file = folder.resolve(name);
      try (OutputStream compressed = new GZIPOutputStream(Files.newOutputStream(file))) {
         compressed.write(image);
      }
      return file.toString();
   }

   private static void readEveryRecordOf(final TridentPackFile pack, final int cylinder, final int head, final int sector) {
      for (int read = 0; read < READS; read++) {
         pack.read(cylinder, head, sector, RECORDS[read % RECORDS.length], read % 2);
      }
   }

   @Test
   void aBlankPackHasItsGeometryAndEveryWord0() {
      final TridentPackFile pack = new TridentPackFile(PackGeometry.T80);
      assertSame(PackGeometry.T80, pack.geometry());
      assertEquals(0, pack.read(814, 4, 8, DiskRecord.DATA, 1023));
      assertEquals(0, pack.read(814, 4, 8, DiskRecord.LABEL, 9));
   }

   @Test
   void aPackHoldsADataRecordOnlyOnceAWordOfItIsOtherThan0SoABlankT300HoldsItsHeadersAndLabelsAndNotIts289043010Bytes() {
      final TridentPackFile pack = new TridentPackFile(PackGeometry.T300);
      assertEquals(T300_SECTORS * HEADER_AND_LABEL_BYTES, pack.heldBytes());
      pack.write(814, 18, 8, DiskRecord.DATA, 0, (short) 0);
      assertEquals(T300_SECTORS * HEADER_AND_LABEL_BYTES, pack.heldBytes());
      pack.write(814, 18, 8, DiskRecord.DATA, 0, (short) 0x1234);
      pack.write(814, 18, 8, DiskRecord.DATA, 1023, (short) 0x5678);
      assertEquals(T300_SECTORS * HEADER_AND_LABEL_BYTES + DATA_BYTES, pack.heldBytes());
      assertEquals((short) 0x1234, pack.read(814, 18, 8, DiskRecord.DATA, 0));
      assertEquals((short) 0x5678, pack.read(814, 18, 8, DiskRecord.DATA, 1023));
      assertEquals(0, pack.read(814, 18, 7, DiskRecord.DATA, 0));
   }

   @Test
   void anImageIsLaidOutAsContrAlto2DoesPerCylinderHeadAndSectorOneSkippedWord2Header10LabelAnd1024DataWordsLowByteFirst() throws IOException {
      final byte[] image  = new byte[T80_IMAGE_BYTES];
      final int    sector = sectorOffset(1, 2, 3);
      image[sector + 2 + 2]         = 0x34;
      image[sector + 2 + 3]         = 0x12;
      image[sector + 2 + 4 + 18]    = 0x78;
      image[sector + 2 + 4 + 19]    = 0x56;
      image[sector + 2 + 24 + 2046] = (byte) 0xBC;
      image[sector + 2 + 24 + 2047] = (byte) 0x9A;
      final TridentPackFile pack = new TridentPackFile(writeImage("layout.dsk80", image));
      assertEquals((short) 0x1234, pack.read(1, 2, 3, DiskRecord.HEADER, 1));
      assertEquals((short) 0x5678, pack.read(1, 2, 3, DiskRecord.LABEL, 9));
      assertEquals((short) 0x9ABC, pack.read(1, 2, 3, DiskRecord.DATA, 1023));
   }

   @Test
   void aPackReadFromAnImageIsItsOwnCopyOfIt() throws IOException {
      final byte[] image  = new byte[T80_IMAGE_BYTES];
      final int    sector = sectorOffset(814, 4, 8);
      image[sector + 2 + 24 + 2046] = (byte) 0xBC;
      image[sector + 2 + 24 + 2047] = (byte) 0x9A;
      final String                      path = writeImage("last-word.dsk80", image);
      final TridentPackFile pack = new TridentPackFile(path);
      pack.write(814, 4, 8, DiskRecord.DATA, 1023, (short) 0x1111);
      assertEquals((short) 0x1111, pack.read(814, 4, 8, DiskRecord.DATA, 1023));
      assertEquals((short) 0x9ABC, new TridentPackFile(path).read(814, 4, 8, DiskRecord.DATA, 1023));
   }

   @Test
   void aPackReadsFromAnImageOnlyTheDataRecordsThatAreNotAll0() throws IOException {
      final byte[] image  = new byte[T80_IMAGE_BYTES];
      final int    sector = sectorOffset(814, 4, 8);
      image[sector + 2]             = 0x01;
      image[sector + 2 + 24 + 2047] = (byte) 0x9A;
      final TridentPackFile pack = new TridentPackFile(writeImage("one-data-record.dsk80", image));
      assertEquals(T80_SECTORS * HEADER_AND_LABEL_BYTES + DATA_BYTES, pack.heldBytes());
      assertEquals((short) 0x0001, pack.read(814, 4, 8, DiskRecord.HEADER, 0));
      assertEquals((short) 0x9A00, pack.read(814, 4, 8, DiskRecord.DATA, 1023));
   }

   @Test
   void anImageWhoseSizeIsNotItsGeometrysIsAnErrorThatSaysWhatItHoldsAsContrAlto2RefusesIt() throws IOException {
      final String           shorter  = writeImage("one-sector.dsk300", new byte[SECTOR_BYTES]);
      final String           longer   = writeImage("one-more.dsk80", new byte[T80_IMAGE_BYTES + 1]);
      final RuntimeException tooShort = assertThrows(RuntimeException.class, () -> new TridentPackFile(shorter));
      final RuntimeException tooLong  = assertThrows(RuntimeException.class, () -> new TridentPackFile(longer));
      assertEquals("Trident pack image " + shorter + " holds 2074 bytes, not the 289043010 of its geometry", tooShort.getMessage());
      assertEquals("Trident pack image " + longer + " holds 76063951 bytes, not the 76063950 of its geometry", tooLong.getMessage());
   }

   @Test
   void aMissingImageIsAnErrorThatNamesIt() {
      final String           path  = folder.resolve("missing.dsk300").toString();
      final RuntimeException error = assertThrows(RuntimeException.class, () -> new TridentPackFile(path));
      assertEquals("no Trident pack image file " + path, error.getMessage());
   }

   @Test
   void anImageCompressedWithGzipIsReadUnderTheImagesOwnNameAsTheWebAndIOSCarryATridentPack() throws IOException {
      final byte[] image  = new byte[T80_IMAGE_BYTES];
      final int    sector = sectorOffset(814, 4, 8);
      image[sector + 2 + 24 + 2046] = (byte) 0xBC;
      image[sector + 2 + 24 + 2047] = (byte) 0x9A;
      final TridentPackFile pack = new TridentPackFile(writeCompressedImage("compressed.dsk80", image));
      assertEquals((short) 0x9ABC, pack.read(814, 4, 8, DiskRecord.DATA, 1023));
   }

   @Test
   void aCompressedImageWhoseSizeIsNotItsGeometrysIsAnError() throws IOException {
      final String shorter = writeCompressedImage("compressed-sector.dsk80", new byte[SECTOR_BYTES]);
      final String longer  = writeCompressedImage("compressed-extra.dsk80", new byte[T80_IMAGE_BYTES + 1]);
      assertThrows(IllegalStateException.class, () -> new TridentPackFile(shorter));
      assertThrows(IllegalStateException.class, () -> new TridentPackFile(longer));
   }

   @Test
   void readingAWordMakesNoObject() {
      final TridentPackFile pack = new TridentPackFile(PackGeometry.T80);
      pack.write(1, 2, 3, DiskRecord.DATA, 0, (short) 1);
      assertTrue(ThreadAllocation.allocatedBytesOf(() -> readEveryRecordOf(pack, 1, 2, 3)) < READS);
      assertTrue(ThreadAllocation.allocatedBytesOf(() -> readEveryRecordOf(pack, 3, 2, 1)) < READS);
   }

}
