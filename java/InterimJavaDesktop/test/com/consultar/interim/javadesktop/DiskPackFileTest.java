package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.nio.file.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.disk.*;
import com.consultar.interim.platform.files.*;

class DiskPackFileTest {

   private static final int SECTOR_BYTES   = 534;
   private static final int CYLINDER_BYTES = 24 * SECTOR_BYTES;
   private static final int SKIPPED_BYTES  = 2;
   private static final int HEADER_BYTES   = 4;
   private static final int LABEL_BYTES    = 16;

   @TempDir
   Path folder;

   private static int sectorOffset(final int cylinder, final int head, final int sector) {
      return ((cylinder * 2 + head) * 12 + sector) * SECTOR_BYTES;
   }

   private static byte[] twoCylindersWith(final int offset, final int low, final int high) {
      final byte[] image = new byte[2 * CYLINDER_BYTES];
      image[offset]     = (byte) low;
      image[offset + 1] = (byte) high;
      return image;
   }

   @Test
   void theGeometryHasTheCylindersOfTheImageAndTheHeadsAndSectorsOfADiabloPack() {
      final PackGeometry geometry = new DiskPackFile(Bytes.listOf(new byte[2 * CYLINDER_BYTES])).geometry();
      assertEquals(2, geometry.cylinders());
      assertEquals(2, geometry.heads());
      assertEquals(12, geometry.sectors());
   }

   @Test
   void theGeometryIsMeasuredOnceSoTheDriveMakesNoObjectForEachSectorItLoads() {
      final DiskPackFile pack = new DiskPackFile(Bytes.listOf(new byte[2 * CYLINDER_BYTES]));
      assertSame(pack.geometry(), pack.geometry());
   }

   @Test
   void aWordOfTheDataRecordIsReadLowByteFirstAfterTheHeaderAndTheLabel() {
      final int          offset = sectorOffset(1, 1, 3) + SKIPPED_BYTES + HEADER_BYTES + LABEL_BYTES + 2 * 5;
      final DiskPackFile pack   = new DiskPackFile(Bytes.listOf(twoCylindersWith(offset, 0064, 0022)));
      assertEquals((short) 0011064, pack.read(1, 1, 3, DiskRecord.DATA, 5));
   }

   @Test
   void theHeaderRecordStartsAfterTheTwoSkippedBytesOfTheSector() {
      final int          offset = sectorOffset(0, 1, 0) + SKIPPED_BYTES;
      final DiskPackFile pack   = new DiskPackFile(Bytes.listOf(twoCylindersWith(offset, 0377, 0377)));
      assertEquals((short) 0177777, pack.read(0, 1, 0, DiskRecord.HEADER, 0));
   }

   @Test
   void theLabelRecordStartsAfterTheHeader() {
      final int          offset = sectorOffset(1, 0, 11) + SKIPPED_BYTES + HEADER_BYTES + 2 * 7;
      final DiskPackFile pack   = new DiskPackFile(Bytes.listOf(twoCylindersWith(offset, 1, 0)));
      assertEquals((short) 1, pack.read(1, 0, 11, DiskRecord.LABEL, 7));
   }

   @Test
   void aWrittenWordIsReadBack() {
      final DiskPackFile pack = new DiskPackFile(Bytes.listOf(new byte[2 * CYLINDER_BYTES]));
      pack.write(1, 1, 11, DiskRecord.DATA, 255, (short) 0123456);
      assertEquals((short) 0123456, pack.read(1, 1, 11, DiskRecord.DATA, 255));
   }

   @Test
   void writingOnThePackDoesNotChangeTheImageItWasMadeFrom() {
      final byte[]       image = new byte[CYLINDER_BYTES];
      final DiskPackFile pack  = new DiskPackFile(Bytes.listOf(image));
      pack.write(0, 0, 0, DiskRecord.HEADER, 0, (short) 0177777);
      assertEquals(0, image[SKIPPED_BYTES]);
   }

   @Test
   void aPackFileIsReadWhole() throws IOException {
      final int  offset = sectorOffset(1, 1, 11) + SKIPPED_BYTES + HEADER_BYTES;
      final Path file   = folder.resolve("two-cylinders.dsk");
      Files.write(file, twoCylindersWith(offset, 042, 0));
      assertEquals((short) 042, new DiskPackFile(file.toString()).read(1, 1, 11, DiskRecord.LABEL, 0));
   }

   @Test
   void aMissingPackFileIsAnErrorThatNamesIt() {
      final String           path  = folder.resolve("missing.dsk").toString();
      final RuntimeException error = assertThrows(RuntimeException.class, () -> new DiskPackFile(path));
      assertEquals("no disk pack image file " + path, error.getMessage());
   }

   @Test
   void aPackFileOfPartOfACylinderIsAnErrorThatSaysWhatItHolds() throws IOException {
      final Path file = folder.resolve("short.dsk");
      Files.write(file, new byte[CYLINDER_BYTES + 1]);
      final RuntimeException error = assertThrows(RuntimeException.class, () -> new DiskPackFile(file.toString()));
      assertEquals("disk pack image " + file + " holds 12817 bytes, not one or more cylinders of 12816", error.getMessage());
   }

   @Test
   void anEmptyPackFileIsAnError() throws IOException {
      final Path file = folder.resolve("empty.dsk");
      Files.write(file, new byte[0]);
      final RuntimeException error = assertThrows(RuntimeException.class, () -> new DiskPackFile(file.toString()));
      assertEquals("disk pack image " + file + " holds 0 bytes, not one or more cylinders of 12816", error.getMessage());
   }

}
