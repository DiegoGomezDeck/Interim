package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.nio.file.*;
import java.util.*;
import java.util.stream.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.function.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.audio.*;
import com.consultar.interim.dover.*;
import com.consultar.interim.host.help.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.platform.snapshots.*;

class RoomAltos_JavaDesktopTest {

   private static final double FRAME_MILLIS = 20;
   private static final int    FIRST        = 0;
   private static final int    SECOND       = 1;
   private static final int    ONLY_LANE    = 0;
   private static final int    A            = 0x04;
   private static final String SIEVE        = "prime-sieve";
   private static final String SIEVE_RUN    = "runs/prime-sieve.json";
   private static final String SIEVE_ROMS   = "roms/sieve";

   private final MillisClockFake         host   = new MillisClockFake();
   private final RoomClock               clock  = new RoomClock(host);
   private final FrameTimersFake         timers = new FrameTimersFake();
   private final RunArgument_JavaDesktop room   = XmsmallResources.committedRoom("two-stations");
   private final RoomAltos_JavaDesktop   altos  = altosOf(room);
   private double                        millis = 0;

   @TempDir
   Path folder;

   private RoomAltos_JavaDesktop altosOf(final RunArgument_JavaDesktop argument) {
      return new RoomAltos_JavaDesktop(argument, new NoAudioSink(), clock, timers);
   }

   private String savedWith(final SnapshotContents contents) {
      final String path = folder.resolve("two-stations.snapshot").toString();
      altos.snapshots().save(altos.snapshots().take(), contents, path);
      return path;
   }

   private String sieveWithoutXeroxsROMs() throws IOException {
      final Path resources = folder.resolve("sieve");
      copy(SIEVE_RUN, resources);
      try (Stream<Path> roms = Files.list(XmsmallResources.ALL.resolve(SIEVE_ROMS))) {
         for (final Path rom : roms.toList()) {
            copy(SIEVE_ROMS + "/" + rom.getFileName(), resources);
         }
      }
      return resources.toString();
   }

   private static void copy(final String file, final Path resources) throws IOException {
      final Path copied = resources.resolve(file);
      Files.createDirectories(copied.getParent());
      Files.copy(XmsmallResources.ALL.resolve(file), copied);
   }

   private void runFrames(final int frames) {
      runFrames(altos, frames);
   }

   private void runFrames(final RoomAltos_JavaDesktop running, final int frames) {
      for (int frame = 0; frame < frames; frame++) {
         millis += FRAME_MILLIS;
         host.setNowMillis(millis);
         running.running().step();
         timers.fire(ONLY_LANE);
      }
   }

   private boolean isAtRest(final int machine) {
      return altos.machine(machine).session().input().isAtRest();
   }

   @AfterEach
   void switchOff() {
      altos.running().switchOff();
   }

   @Test
   void eachAltoOfTheRoomIsAMachineWithASessionOfItsOwnRun() {
      assertEquals(2, altos.size());
      assertNotSame(altos.machine(FIRST).session(), altos.machine(SECOND).session());
      assertEquals(0101, room.room().machine(FIRST).run().hostAddress());
      assertEquals(0102, room.room().machine(SECOND).run().hostAddress());
   }

   @Test
   void theAltosOnTheRoomsCableRunTogetherInTheThreadOfTheirOneLane() {
      assertEquals(1, timers.size());
      runFrames(2);
      final long cycles = altos.machine(FIRST).session().cycles();
      assertTrue(cycles > 0);
      assertEquals(cycles, altos.machine(SECOND).session().cycles(), cycles / 1000.0);
   }

   @Test
   void theRoomStartsInTheOverviewWhereTheKeysGoToNoAlto() {
      assertNull(altos.running().stage().focused());
      altos.running().input().keyDown(A);
      assertTrue(isAtRest(FIRST));
      assertTrue(isAtRest(SECOND));
   }

   @Test
   void theKeysGoToTheAltoTheStageFocuses() {
      altos.running().stage().focus(SECOND);
      altos.running().input().keyDown(A);
      assertTrue(isAtRest(FIRST));
      assertFalse(isAtRest(SECOND));
      assertEquals(SECOND, altos.running().shownMachine());
   }

   @Test
   void eachMachineShowsInTheViewItIsGivenLaterWithTheLabelOfItsAltoInTheTitle() {
      final AltoViewSpy view = new AltoViewSpy();
      altos.showIn(SECOND, view);
      runFrames(1);
      assertTrue(view.frames > 0);
      assertEquals("Interim: 102 Alto II XM: FTP Server", view.title());
   }

   @Test
   void itsCommandsGiveThePrintedSheetsOfTheAltoTheyAreAskedFor() {
      altos.machine(SECOND).session().putBackInPrintTray(BlankSheet.at(7));
      assertEquals(List.of(), altos.commands().printedSheets(FIRST));
      assertEquals(List.of(7), altos.commands().printedSheets(SECOND).stream().map(PrintedPage::bitsPerInch).toList());
   }

   @Test
   void theRoomIsTakenWithTheFileOfItsDemoAsItIsWhenItIsAskedFor() {
      runFrames(2);
      final RoomSnapshot whole = altos.snapshots().take();
      runFrames(1);
      assertEquals(room.file().json(), whole.roomFile().json());
      assertEquals("rooms/two-stations.json", whole.roomFile().demo());
      assertTrue(whole.hasPROMs());
      assertEquals(2, whole.size());
   }

   @Test
   void aSnapshotIsSavedWithOnlyWhatIsChosenAndItsNotes() {
      runFrames(1);
      final RoomSnapshot saved = new RoomSnapshot(savedWith(new SnapshotContents(false, false, new SnapshotNotes(" Two stations ", "Ada"))));
      assertFalse(saved.hasPROMs());
      assertEquals("Two stations", saved.notes().description());
      assertEquals("Ada", saved.notes().author());
      assertEquals(List.of("contralto2/Disks/diag.dsk", "contralto2/Disks/diag.dsk"), OriginalPacks.neededBy(saved, room.room()));
   }

   @Test
   void aSavedSnapshotOpensInTheRoomItCarriesAndEachAltoGoesOnFromWhereItWas() {
      runFrames(2);
      final RunArgument_JavaDesktop opened = RunArgument_JavaDesktop.of(savedWith(new SnapshotContents(true, true, new SnapshotNotes())), XmsmallResources.ALL.toString());
      final RoomAltos_JavaDesktop   again  = altosOf(opened);
      try {
         assertEquals(room.room().name(), opened.room().name());
         assertEquals(altos.machine(FIRST).session().cycles(), again.machine(FIRST).session().cycles());
         assertEquals(altos.machine(SECOND).session().cycles(), again.machine(SECOND).session().cycles());
      }
      finally {
         again.running().switchOff();
      }
   }

   @Test
   void aSnapshotWithoutItsDisksOrItsROMsOpensOnlyWhereTheyAre() {
      runFrames(1);
      final String     withoutDisks = savedWith(new SnapshotContents(false, true, new SnapshotNotes()));
      final String     elsewhere    = folder.resolve("elsewhere").toString();
      final Executable disks        = () -> RunArgument_JavaDesktop.of(withoutDisks, elsewhere);
      assertEquals("the disk diag.dsk is not here, and this snapshot does not carry it whole", assertThrows(IllegalStateException.class, disks).getMessage());
      final String     withoutROMs = savedWith(new SnapshotContents(true, false, new SnapshotNotes()));
      final Executable roms        = () -> RunArgument_JavaDesktop.of(withoutROMs, elsewhere);
      assertEquals("the ROMs of the Alto II XM are not here, and this snapshot does not carry them", assertThrows(IllegalStateException.class, roms).getMessage());
   }

   @Test
   void anAltoWithROMsOfItsOwnBootsOnThemWhereThereAreNoneOfXeroxs() throws IOException {
      final RoomAltos_JavaDesktop sieve = altosOf(RunArgument_JavaDesktop.of(SIEVE, sieveWithoutXeroxsROMs()));
      try {
         runFrames(sieve, 2);
         assertTrue(sieve.machine(FIRST).session().cycles() > 0);
      }
      finally {
         sieve.running().switchOff();
      }
   }

   @Test
   void aSnapshotWithoutTheROMsOfAnAltoWithROMsOfItsOwnOpensWhereThoseROMsAre() throws IOException {
      final String                  resources = sieveWithoutXeroxsROMs();
      final RunArgument_JavaDesktop sieve     = XmsmallResources.committedRoom(SIEVE);
      final RoomAltos_JavaDesktop   running   = altosOf(sieve);
      final String                  saved     = folder.resolve("sieve.snapshot").toString();
      try {
         running.snapshots().save(running.snapshots().take(), new SnapshotContents(true, false, new SnapshotNotes()), saved);
      }
      finally {
         running.running().switchOff();
      }
      assertEquals(SIEVE_ROMS, RunArgument_JavaDesktop.of(saved, resources).room().machine(FIRST).run().roms());
   }

}
