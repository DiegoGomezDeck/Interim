package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.nio.file.*;
import java.util.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.cpu.*;
import com.consultar.interim.host.session.*;
import com.consultar.interim.platform.files.*;
import com.consultar.interim.platform.running.*;
import com.consultar.interim.platform.snapshots.*;
import com.consultar.interim.shared.*;
import com.consultar.interim.system.*;

class InstalledPROMsTest {

   private static final String XEROX = "\"drive0\": null";
   private static final String OWN   = "\"roms\": \"roms/sieve\", \"drive0\": null";
   private static final String ALTO  = "Alto II XM";

   @TempDir
   Path folder;

   private static Run runWith(final String keys) {
      return RunJSON.read("x.json", "{" + keys + "}");
   }

   private void write(final String path, final byte... image) throws IOException {
      final Path file = folder.resolve(path);
      Files.createDirectories(file.getParent());
      Files.write(file, image);
   }

   private void writeRunning(final String path) throws IOException {
      final AltoSystem system = SystemName.named(ALTO);
      for (int prom = 0; prom < system.proms(); prom++) {
         writeRunning(path, system.prom(prom));
      }
      writeRunning(path, system.dispatchPROMChip().prom());
   }

   private void writeRunning(final String path, final String prom) throws IOException {
      final PROMImages proms = new RunningPROMsFake();
      final byte[]     image = new byte[proms.size(prom)];
      for (int address = 0; address < image.length; address++) {
         image[address] = (byte) proms.read(prom, address);
      }
      write(path + "/" + prom, image);
   }

   private InstalledPROMs installedIn(final String xerox) {
      return new InstalledPROMs(folder.toString(), folder.resolve(xerox).toString());
   }

   @Test
   void aRunWithROMsOfItsOwnTakesThemFromItsFolderInTheResources() throws IOException {
      write("roms/sieve/U55", (byte) 5);
      write("roms/sieve/ACSOURCE.OLD", (byte) 0360);
      final PROMImages proms = InstalledPROMs.withContrAlto2sIn(folder.toString(), "nowhere/restricted").of(runWith(OWN));
      assertEquals(1, proms.size("U55"));
      assertEquals(5, proms.read("U55", 0));
      assertEquals(0360, proms.read("ACSOURCE.OLD", 0));
   }

   @Test
   void aPROMImageThatIsNotThereIsNamed() {
      final PROMImages       proms   = installedIn("proms").of(runWith(OWN));
      final RuntimeException missing = assertThrows(IllegalStateException.class, () -> proms.size("U64"));
      assertEquals("no PROM image file " + folder.resolve("roms/sieve/U64"), missing.getMessage());
   }

   @Test
   void aRunThatNamesNoROMsTakesThoseOfItsSystemInContrAlto2sFolder() throws IOException {
      write("contralto2/ROM/AltoII/C0", (byte) 2);
      write("contralto2/ROM/AltoI/C0", (byte) 1);
      final InstalledPROMs installed = InstalledPROMs.withContrAlto2sIn("nowhere", folder.toString());
      assertEquals(2, installed.of(runWith(XEROX)).read("C0", 0));
      assertEquals(1, installed.of(runWith("\"system\": \"Alto I\", " + XEROX)).read("C0", 0));
   }

   @Test
   void aRunThatNamesNoROMsTakesThoseOfTheOneFolderOfEverySystem() throws IOException {
      write("proms/U55", (byte) 3);
      assertEquals(3, installedIn("proms").of(runWith(XEROX)).read("U55", 0));
   }

   @Test
   void anImageIsReadFromTheDiskOnce() throws IOException {
      write("proms/U55", (byte) 3);
      final PROMImages proms = installedIn("proms").of(runWith(XEROX));
      proms.read("U55", 0);
      Files.delete(folder.resolve("proms/U55"));
      assertEquals(3, proms.read("U55", 0));
   }

   @Test
   void aSnapshotWithoutThePROMsAsksForThoseOfEachAltoOfTheRoom() throws IOException {
      final Room       room  = RoomJSON.read("two.json", "{\"machines\": [{\"label\": \"Xerox\", \"hostAddress\": \"101\", " + XEROX + "}, {\"label\": \"Own\", \"hostAddress\": \"102\", " + OWN + "}]}");
      final RunSession left  = new RunSession(room.machine(0).run(), new RunningPROMsFake(), "restricted", new ClockedSessionHost());
      final RunSession right = new RunSession(room.machine(1).run(), new RunningPROMsFake(), "restricted", new ClockedSessionHost());
      final RoomSnapshot saved = new RoomSnapshots(room, new RoomLockSpy(), new RoomRunnerSpy(), new RunSessions(List.of(left, right))).take();
      final RoomSnapshot light = saved.withoutPROMs();
      assertDoesNotThrow(() -> saved.requirePROMs(room, installedIn("nowhere")));
      writeRunning("xerox");
      final RuntimeException refused = assertThrows(IllegalStateException.class, () -> light.requirePROMs(room, installedIn("xerox")));
      assertEquals("the ROMs of the Alto II XM are not here, and this snapshot does not carry them", refused.getMessage());
      writeRunning("roms/sieve");
      assertDoesNotThrow(() -> light.requirePROMs(room, installedIn("xerox")));
      assertThrows(IllegalStateException.class, () -> light.requirePROMs(room, installedIn("nowhere")));
   }

}
