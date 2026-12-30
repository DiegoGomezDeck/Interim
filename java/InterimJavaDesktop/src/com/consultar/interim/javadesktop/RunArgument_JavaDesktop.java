package com.consultar.interim.javadesktop;

import java.nio.file.*;
import com.consultar.interim.host.help.*;
import com.consultar.interim.platform.files.*;
import com.consultar.interim.platform.running.*;
import com.consultar.interim.platform.snapshots.*;
import com.consultar.interim.shared.*;

public class RunArgument_JavaDesktop {

   private static final String PACK_SUFFIX     = ".dsk";
   private static final String SNAPSHOT_SUFFIX = ".snapshot";
   private static final String RESTRICTED      = "/restricted";
   private static final String NO_PACKS        = "{\"drive0\": null}";
   private static final String NO_PACK         = "";
   private static final String PACK_IN_DP0     = "{\"drive0\": %s}";
   private static final String QUOTE           = "\"";
   private static final String BACKSLASH       = "\\";
   private static final String RUNS            = "runs";
   private static final String ROOMS           = "rooms";
   private static final String NO_HELP         = "";

   private static final NamedSnapshot NO_SNAPSHOT = new NamedSnapshot(NO_HELP, NO_HELP, NO_HELP, NO_HELP);

   private final Room           _room;
   private final String         _restricted;
   private final InstalledPROMs _proms;
   private final RoomFile       _file;
   private final RoomStart      _start;
   private final NamedSnapshot  _snapshot;
   private final SnapshotNotes  _notes;

   private RunArgument_JavaDesktop(final Room room, final String restricted, final InstalledPROMs proms, final RoomFile file) {
      this(room, restricted, proms, file, new StartFromScratch(restricted), NO_SNAPSHOT, new SnapshotNotes());
   }

   private RunArgument_JavaDesktop(final Room room, final String restricted, final InstalledPROMs proms, final RoomFile file, final RoomStart start, final NamedSnapshot snapshot, final SnapshotNotes notes) {
      _room       = room;
      _restricted = restricted;
      _proms      = proms;
      _file       = file;
      _start      = start;
      _snapshot   = snapshot;
      _notes      = notes;
   }

   public static RunArgument_JavaDesktop of(final String argument, final String resources) {
      if (argument.endsWith(SNAPSHOT_SUFFIX)) {
         return ofSnapshot(argument, resources);
      }
      return argument.endsWith(PACK_SUFFIX) ? ofPack(Paths.get(argument).toAbsolutePath(), resources) : ofName(argument, resources);
   }

   private static InstalledPROMs promsIn(final String resources) {
      return InstalledPROMs.withContrAlto2sIn(resources, resources + RESTRICTED);
   }

   private static RunArgument_JavaDesktop ofSnapshot(final String path, final String resources) {
      final String         restricted = resources + RESTRICTED;
      final InstalledPROMs proms      = promsIn(resources);
      final RoomSnapshot   saved      = new RoomSnapshot(path);
      final RoomFile       file       = saved.roomFile();
      final RoomSnapshot   opened     = new OriginalPacks(restricted).putBackIn(saved, file.room());
      opened.requirePROMs(file.room(), proms);
      final String         name       = nameOf(path);
      return new RunArgument_JavaDesktop(opened.roomOr(file.room()), restricted, proms, file, new StartFromSnapshot(opened), new NamedSnapshot(name, name, name, NO_HELP), opened.notes());
   }

   private static String nameOf(final String path) {
      final String file = Paths.get(path).getFileName().toString();
      return file.substring(0, file.length() - SNAPSHOT_SUFFIX.length());
   }

   private static RunArgument_JavaDesktop ofPack(final Path pack, final String resources) {
      final String file = pack.getFileName().toString();
      return new RunArgument_JavaDesktop(new Room(RunJSON.read(file, NO_PACKS).withPacks(file, NO_PACK)), pack.getParent().toString(), promsIn(resources), new RoomFile(pathOf(RUNS, file), PACK_IN_DP0.formatted(quoted(file))));
   }

   private static String quoted(final String text) {
      return QUOTE + text.replace(BACKSLASH, BACKSLASH + BACKSLASH).replace(QUOTE, BACKSLASH + QUOTE) + QUOTE;
   }

   private static String pathOf(final String folder, final String file) {
      return folder + "/" + file;
   }

   private static RunArgument_JavaDesktop ofName(final String name, final String resources) {
      final String file       = JSONFileName.fileOf(name);
      final String restricted = resources + RESTRICTED;
      if (Files.isRegularFile(Paths.get(resources, RUNS, file))) {
         final RunFolderFiles_JavaDesktop runs = new RunFolderFiles_JavaDesktop(pathOf(resources, RUNS));
         return new RunArgument_JavaDesktop(new Room(new RunNames_JavaDesktop(runs).run(name)), restricted, promsIn(resources), new RoomFile(pathOf(RUNS, file), runs.text(file)));
      }
      if (Files.isRegularFile(Paths.get(resources, ROOMS, file))) {
         final String json = new RunFolderFiles_JavaDesktop(pathOf(resources, ROOMS)).text(file);
         return new RunArgument_JavaDesktop(RoomJSON.read(file, json), restricted, promsIn(resources), new RoomFile(pathOf(ROOMS, file), json));
      }
      throw new IllegalArgumentException("no run or room " + file + " in " + pathOf(resources, RUNS) + " or " + pathOf(resources, ROOMS));
   }

   public Room room() {
      return _room;
   }

   public String restricted() {
      return _restricted;
   }

   public String demo() {
      return _file.demo();
   }

   public InstalledPROMs proms() {
      return _proms;
   }

   public RoomFile file() {
      return _file;
   }

   public RoomStart start() {
      return _start;
   }

   public NamedSnapshot snapshot() {
      return _snapshot;
   }

   public SnapshotNotes notes() {
      return _notes;
   }

}
