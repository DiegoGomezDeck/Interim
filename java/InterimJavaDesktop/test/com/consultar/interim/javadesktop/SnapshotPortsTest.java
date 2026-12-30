package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.nio.file.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.platform.snapshots.*;

class SnapshotPortsTest {

   @TempDir
   Path folder;

   @Test
   void javaSavesTheSameBytesAsEveryOtherPortForTheSameAltoAfterTheSameCycles() throws IOException {
      assertEquals(ReferenceSnapshot.CONTENT, ReferenceSnapshot.contentOf(ReferenceSnapshot.savedIn(folder)));
   }

   @Test
   void javaOpensTheSnapshotTheNativePortSavedInTheRoomItCarriesAndRunsOnFromItAsFromItsOwn() throws IOException {
      final RoomSnapshot saved = ReferenceSnapshot.savedByNative();
      assertEquals(ReferenceSnapshot.file().json(), saved.roomFileOr(new RoomFile("rooms/today.json", "{}")).json());
      assertEquals(ReferenceSnapshot.goneOnFrom(ReferenceSnapshot.savedIn(folder)), ReferenceSnapshot.goneOnFrom(saved));
   }

   @Test
   void javaOpensWithThePROMsItHasASnapshotSavedBeforeItCarriedItsOwn() throws IOException {
      assertFalse(ReferenceSnapshot.savedByNative().hasPROMs());
      assertTrue(ReferenceSnapshot.savedIn(folder).hasPROMs());
   }

   @Test
   void aSnapshotIsWrittenToAFileAndReadFromItAndSaysWhichFileItCannotReadOrWrite() throws IOException {
      final RoomSnapshot saved = ReferenceSnapshot.savedIn(folder).withNotes(new com.consultar.interim.host.help.SnapshotNotes("El tel\u00e9fono de \u00d1u\u00f1oa", "Ada"));
      final String       file  = folder.resolve("one.snapshot").toString();
      saved.writeTo(file);
      final RoomSnapshot read = new RoomSnapshot(file);
      assertEquals(saved.bytes(), read.bytes());
      assertEquals(saved.notes().text(), read.notes().text());
      assertEquals("no snapshot file /nonexistent/one.snapshot", assertThrows(RuntimeException.class, () -> new RoomSnapshot("/nonexistent/one.snapshot")).getMessage());
      assertEquals("cannot write the snapshot /nonexistent/one.snapshot", assertThrows(RuntimeException.class, () -> saved.writeTo("/nonexistent/one.snapshot")).getMessage());
   }

   @Test
   void aDamagedSnapshotIsRefused() throws IOException {
      final java.util.List<Byte> bytes = ReferenceSnapshot.savedByNative().bytes();
      bytes.set(bytes.size() - 1, (byte) (bytes.get(bytes.size() - 1) + 1));
      assertEquals("the snapshot is damaged", assertThrows(RuntimeException.class, () -> RoomSnapshot.from(bytes)).getMessage());
      assertEquals("this is not a snapshot of Interim", assertThrows(RuntimeException.class, () -> RoomSnapshot.from(bytes.subList(1, 100))).getMessage());
   }

   @Test
   void theOriginalPacksTakeOutOfASnapshotWhatItsPackHasAsTheOriginalAndPutItBack() throws IOException {
      final RoomSnapshot  whole     = ReferenceSnapshot.savedIn(folder);
      final OriginalPacks originals = new OriginalPacks(folder.toString());
      final RoomSnapshot  light     = originals.takenOutOf(whole, ReferenceSnapshot.file().room());
      assertEquals(java.util.List.of("reference.dsk"), OriginalPacks.neededBy(light, ReferenceSnapshot.file().room()));
      assertTrue(OriginalPacks.neededBy(whole, ReferenceSnapshot.file().room()).isEmpty());
      assertEquals(whole.bytes(), originals.putBackIn(light, ReferenceSnapshot.file().room()).bytes());
      Files.delete(folder.resolve("reference.dsk"));
      assertEquals("the disk reference.dsk is not here, and this snapshot does not carry it whole", assertThrows(RuntimeException.class, () -> originals.putBackIn(light, ReferenceSnapshot.file().room())).getMessage());
   }

}
