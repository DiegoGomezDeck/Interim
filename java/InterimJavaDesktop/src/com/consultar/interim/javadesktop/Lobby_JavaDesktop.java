package com.consultar.interim.javadesktop;

import java.util.*;
import java.util.stream.*;
import com.consultar.interim.host.lobby.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.platform.files.*;
import com.consultar.interim.shared.*;

public class Lobby_JavaDesktop {

   private static final List<NamedSnapshot> NO_SNAPSHOTS = List.of();
   private static final String              NO_STORY     = "";
   private static final String              NO_NOTICE    = "";
   private static final String              BETWEEN      = " · ";
   private static final String              LINE         = "\n";
   private static final String              NONE_FOUND   = "No demo has that text.";
   private static final String              NO_DISKS     = "No demo has its disks yet. Run ./fetch-resources.sh and open Interim again.";

   private final List<String>    _arguments = new ArrayList<>();
   private final List<LobbyCard> _cards     = new ArrayList<>();
   private final int             _roomCount;
   private final List<String>    _problems;
   private final LobbySelection  _selection;

   public Lobby_JavaDesktop(final RoomCatalogue rooms, final RunCatalogue runs, final String resources, final String restricted, final ResourceFiles files) {
      final List<LobbyEntry> entries = new ArrayList<>();
      for (int index = 0; index < rooms.size(); index++) {
         final Room room = withWhatTheDesktopOpens(rooms.room(index));
         addIfAvailable(rooms.file(index), room, LobbyCard.ofRoom(room, resources, restricted, files), entries);
      }
      _roomCount = _cards.size();
      for (int index = 0; index < runs.size(); index++) {
         final Room run = withWhatTheDesktopOpens(runs.room(index));
         addIfAvailable(runs.run(index).file(), run, LobbyCard.ofRun(run, resources, restricted, files), entries);
      }
      _problems  = Stream.concat(rooms.problems().stream(), runs.problems().stream()).collect(Collectors.toList());
      _selection = new LobbySelection(entries);
   }

   public static Lobby_JavaDesktop in(final String resources) {
      final RoomCatalogue rooms = new RoomCatalogue(new RunFolderFiles_JavaDesktop(resources + "/rooms"));
      final RunCatalogue  runs  = new RunCatalogue(new RunFolderFiles_JavaDesktop(resources + "/runs"));
      return new Lobby_JavaDesktop(rooms, runs, resources, resources + "/restricted", new LocalResourceFiles());
   }

   private void addIfAvailable(final String file, final Room demo, final LobbyCard card, final List<LobbyEntry> entries) {
      if (card.isAvailable()) {
         _arguments.add(JSONFileName.nameOf(file));
         _cards.add(card);
         entries.add(new LobbyEntry(demo, NO_SNAPSHOTS));
      }
   }

   private static Room withWhatTheDesktopOpens(final Room demo) {
      return demo.withSnapshots(NO_SNAPSHOTS).withEntry(NO_STORY);
   }

   public int size() {
      return _cards.size();
   }

   public int roomCount() {
      return _roomCount;
   }

   public LobbyCard card(final int demo) {
      return _cards.get(demo);
   }

   public String argumentOf(final int demo) {
      return _arguments.get(demo);
   }

   public String traitsOf(final int demo) {
      final Stream<String> icons = card(demo).icons().stream().map(LobbyIcon::title);
      return Stream.concat(Stream.of(card(demo).backportLabel(), card(demo).altos()), icons).filter(trait -> !trait.isEmpty()).collect(Collectors.joining(BETWEEN));
   }

   public List<LobbyIcon> filters() {
      return _selection.filters();
   }

   public String filter() {
      return _selection.filter();
   }

   public void choose(final String filter) {
      _selection.choose(filter);
   }

   public String text() {
      return _selection.text();
   }

   public void search(final String text) {
      _selection.search(text);
   }

   public boolean shows(final int demo) {
      return _selection.shows(demo);
   }

   public String commandFoundIn(final int demo) {
      return _selection.commandFoundIn(demo);
   }

   private boolean showsAnyOf(final int first, final int end) {
      return IntStream.range(first, end).anyMatch(this::shows);
   }

   public boolean titlesTheRooms() {
      return showsAnyOf(0, _roomCount);
   }

   public boolean titlesTheRuns() {
      return _roomCount > 0 && showsAnyOf(_roomCount, size());
   }

   private String missing() {
      if (_cards.isEmpty()) {
         return NO_DISKS;
      }
      return showsAnyOf(0, size()) ? NO_NOTICE : NONE_FOUND;
   }

   public String notice() {
      return Stream.concat(_problems.stream(), Stream.of(missing())).filter(line -> !line.isEmpty()).collect(Collectors.joining(LINE));
   }

}
