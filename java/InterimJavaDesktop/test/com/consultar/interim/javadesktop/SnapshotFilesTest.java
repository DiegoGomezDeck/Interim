package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.nio.file.*;
import java.util.*;
import java.util.zip.GZIPOutputStream;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.disk.*;
import com.consultar.interim.platform.files.*;
import com.consultar.interim.platform.hashing.*;

class SnapshotFilesTest {

   private static final int DIABLO_31_BYTES  = 203 * 24 * 534;
   private static final int T80_IMAGE_BYTES  = 76063950;
   private static final int T80_SECTOR_BYTES = 2074;

   @TempDir
   Path folder;

   private static List<Byte> uneven(final int count) {
      final byte[] bytes = new byte[count];
      new Random(1).nextBytes(bytes);
      return Bytes.listOf(bytes);
   }

   @Test
   void theBytesOfATextAreItsUTF8AndGiveTheTextBack() {
      final List<Byte> bytes = Bytes.ofText("a\u00f1o");
      assertEquals(List.of((byte) 'a', (byte) 0xC3, (byte) 0xB1, (byte) 'o'), bytes);
      assertEquals("a\u00f1o", Bytes.textOf(bytes));
   }

   @Test
   void aPartOfTheBytesIsACopyNoneOfThemToo() {
      final List<Byte> bytes = uneven(4);
      final List<Byte> part  = Bytes.part(bytes, 1, 2);
      assertEquals(bytes.subList(1, 3), part);
      part.add((byte) 1);
      assertEquals(4, bytes.size());
      assertTrue(Bytes.part(bytes, 4, 0).isEmpty());
   }

   @Test
   void theCRC32OfTheDigits1To9IsCBF43926InPartsToo() {
      final CRC32 checksum = new CRC32();
      assertEquals(0, checksum.value());
      checksum.add(Bytes.ofText("1234"));
      checksum.add(Bytes.ofText("56789"));
      assertEquals(0xCBF43926, checksum.value());
   }

   @Test
   void theInflaterGivesBackWhatTheDeflaterCompressedNoneFewOrMany() {
      for (final int count : new int[] { 0, 3, 200001 }) {
         assertEquals(uneven(count), Inflater.inflated(Deflater.compressed(uneven(count))));
      }
   }

   @Test
   void theInflaterRefusesBytesThatAreNotCompressedOrAreCutShort() {
      final List<Byte> compressed = Deflater.compressed(uneven(1000));
      for (final List<Byte> damaged : List.of(uneven(3), compressed.subList(0, 500))) {
         assertEquals("the compressed bytes are damaged", assertThrows(RuntimeException.class, () -> Inflater.inflated(damaged)).getMessage());
      }
   }

   @Test
   void aDiabloPackGivesTheImageOfASectorAndTakesIt() {
      final DiskPackFile pack  = new DiskPackFile(uneven(DIABLO_31_BYTES));
      final DiskPackFile blank = new DiskPackFile(Bytes.listOf(new byte[DIABLO_31_BYTES]));
      pack.write(0, 1, 2, DiskRecord.DATA, 7, (short) 0xBEEF);
      blank.replace(14, pack.imageOf(14));
      assertEquals(pack.imageOf(14), blank.imageOf(14));
      assertEquals((short) 0xBEEF, blank.read(0, 1, 2, DiskRecord.DATA, 7));
      assertEquals(pack.bytes().subList(14 * 534, 15 * 534), blank.imageOf(14));
      assertEquals(0, blank.read(0, 1, 3, DiskRecord.DATA, 7));
   }

   @Test
   void aDiabloPackRefusesAFileThatIsNotThereOrIsNotWholeCylinders() throws IOException {
      final String shortFile = Files.write(folder.resolve("short.dsk"), new byte[7]).toString();
      assertEquals("no disk pack image file /nonexistent/one.dsk", assertThrows(RuntimeException.class, () -> new DiskPackFile("/nonexistent/one.dsk")).getMessage());
      assertTrue(assertThrows(RuntimeException.class, () -> new DiskPackFile(shortFile)).getMessage().startsWith("disk pack image " + shortFile + " holds 7 bytes"));
   }

   @Test
   void aTridentPackIsCompressedSectorBySectorAndComesBackFromTheCompressedBytes() {
      final TridentPackFile pack     = new TridentPackFile(PackGeometry.T80);
      final Deflater        deflater = new Deflater();
      pack.write(814, 4, 8, DiskRecord.DATA, 1023, (short) 0x1234);
      pack.write(100, 2, 4, DiskRecord.LABEL, 1, (short) 0x8001);
      pack.addTo(deflater);
      final List<Byte>      compressed = deflater.finish();
      final TridentPackFile again      = new TridentPackFile(PackGeometry.T80, new Inflater(compressed), "Trident drive 0");
      assertEquals((short) 0x1234, again.read(814, 4, 8, DiskRecord.DATA, 1023));
      assertEquals((short) 0x8001, again.read(100, 2, 4, DiskRecord.LABEL, 1));
      assertEquals(pack.heldBytes(), again.heldBytes());
      assertEquals(pack.imageOf(815 * 5 * 9 - 1), again.imageOf(815 * 5 * 9 - 1));
      assertEquals("Trident pack image Trident drive 0 holds 3 bytes, not the 76063950 of its geometry",
                   assertThrows(RuntimeException.class, () -> new TridentPackFile(PackGeometry.T80, new Inflater(Deflater.compressed(uneven(3))), "Trident drive 0")).getMessage());
   }

   @Test
   void aTridentPackTakesTheImageOfASector() {
      final TridentPackFile pack = new TridentPackFile(PackGeometry.T80);
      pack.write(0, 0, 1, DiskRecord.DATA, 5, (short) 77);
      final List<Byte> image = pack.imageOf(1);
      assertEquals(T80_SECTOR_BYTES, image.size());
      pack.replace(1, pack.imageOf(0));
      assertEquals(0, pack.read(0, 0, 1, DiskRecord.DATA, 5));
      pack.replace(2, image);
      assertEquals(77, pack.read(0, 0, 2, DiskRecord.DATA, 5));
   }

   @Test
   void aTridentPackIsReadFromItsFileCompressedOrNotAndAMissingOneIsRefused() throws IOException {
      final byte[] image = new byte[T80_IMAGE_BYTES];
      image[2] = 7;
      final Path plain      = Files.write(folder.resolve("plain.dsk80"), image);
      final Path compressed = folder.resolve("compressed.dsk80");
      try (OutputStream out = new GZIPOutputStream(Files.newOutputStream(compressed))) {
         out.write(image);
      }
      assertEquals(7, new TridentPackFile(plain.toString()).read(0, 0, 0, DiskRecord.HEADER, 0));
      assertEquals(7, new TridentPackFile(compressed.toString()).read(0, 0, 0, DiskRecord.HEADER, 0));
      assertEquals("no Trident pack image file /nonexistent/one.dsk80", assertThrows(RuntimeException.class, () -> new TridentPackFile("/nonexistent/one.dsk80")).getMessage());
   }

}
