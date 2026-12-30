package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.nio.file.*;
import java.util.*;
import java.util.stream.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.host.room.*;

class Lobby_JavaDesktopTest {

   @TempDir
   Path folder;

   private LobbyResources resources;

   @BeforeEach
   void makeTheResources() throws IOException {
      resources = new LobbyResources(folder);
   }

   private Lobby_JavaDesktop lobby() {
      return resources.lobby();
   }

   private static List<String> shownIn(final Lobby_JavaDesktop lobby) {
      return IntStream.range(0, lobby.size()).filter(lobby::shows).mapToObj(demo -> lobby.card(demo).name()).collect(Collectors.toList());
   }

   private static List<String> filtersOf(final Lobby_JavaDesktop lobby) {
      return lobby.filters().stream().map(LobbyIcon::title).collect(Collectors.toList());
   }

   @Test
   void theDemosAreTheRunsOfTheResourcesInTheOrderOfTheirFiles() throws IOException {
      resources.installRun("music", "");
      resources.installRun("games", "");
      assertEquals(List.of("games", "music"), shownIn(lobby()));
   }

   @Test
   void aRunWithoutItsPackIsNotADemoToOpen() throws IOException {
      resources.installRun("games", "");
      resources.writeRun("ivy", "{\"drive0\": \"ivy.dsk\"}");
      assertEquals(List.of("games"), shownIn(lobby()));
   }

   @Test
   void theArgumentOfADemoOpensItsRun() throws IOException {
      resources.installRun("games", "");
      final RunArgument_JavaDesktop argument = RunArgument_JavaDesktop.of(lobby().argumentOf(0), resources.folder());
      assertEquals("games.json", argument.room().machine(0).run().file());
   }

   @Test
   void theRoomsOfSeveralAltosComeBeforeTheRunsAndSayHowManyAltosTheyHave() throws IOException {
      resources.installRun("games", "");
      resources.installRoom("network-chat", ", \"topics\": [\"network\"]");
      final Lobby_JavaDesktop lobby = lobby();
      assertEquals(List.of("network-chat", "games"), shownIn(lobby));
      assertEquals("2 Altos · Network", lobby.traitsOf(0));
      assertEquals(1, lobby.roomCount());
   }

   @Test
   void aRoomWithoutOneOfItsPacksIsNotADemoToOpen() throws IOException {
      resources.installRoom("network-chat", "");
      Files.delete(folder.resolve("restricted/network-chat.dsk"));
      assertEquals(List.of(), shownIn(lobby()));
   }

   @Test
   void theArgumentOfARoomOpensIt() throws IOException {
      resources.installRoom("network-chat", "");
      assertEquals(2, RunArgument_JavaDesktop.of(lobby().argumentOf(0), resources.folder()).room().size());
   }

   @Test
   void roomsAndRunsHaveTheirTitlesWhileTheSelectionShowsThem() throws IOException {
      resources.installRun("games", "");
      resources.installRoom("network-chat", "");
      final Lobby_JavaDesktop lobby = lobby();
      assertTrue(lobby.titlesTheRooms());
      assertTrue(lobby.titlesTheRuns());
      lobby.search("chat");
      assertTrue(lobby.titlesTheRooms());
      assertFalse(lobby.titlesTheRuns());
   }

   @Test
   void withNoRoomsTheRunsNeedNoTitle() throws IOException {
      resources.installRun("games", "");
      assertFalse(lobby().titlesTheRuns());
   }

   @Test
   void theLobbyStartsWithTheHighlightsAndAFilterChoosesOthers() throws IOException {
      resources.installRun("games", ", \"featured\": true, \"topics\": [\"games\"]");
      resources.installRun("tests", ", \"topics\": [\"tests\"]");
      final Lobby_JavaDesktop lobby = lobby();
      assertEquals(List.of("Highlights", "All", "Games", "Tests"), filtersOf(lobby));
      assertEquals("highlights", lobby.filter());
      assertEquals(List.of("games"), shownIn(lobby));
      lobby.choose("tests");
      assertEquals("tests", lobby.filter());
      assertEquals(List.of("tests"), shownIn(lobby));
   }

   @Test
   void aSearchFindsADemoByOneOfItsCommandsAndSaysWhich() throws IOException {
      resources.installRun("games", ", \"commands\": [{\"label\": \"Play Pinball\", \"text\": \"pinball\"}]");
      resources.installRun("tests", "");
      final Lobby_JavaDesktop lobby = lobby();
      lobby.search("pinball");
      assertEquals(List.of("games"), shownIn(lobby));
      assertEquals("Play Pinball", lobby.commandFoundIn(0));
   }

   @Test
   void theSnapshotsAndTheStoriesTheDesktopCannotOpenAreNotOffered() throws IOException {
      resources.installRun("games", ", \"entry\": \"games\", \"snapshots\": [{\"label\": \"Ready\", \"name\": \"Ready\", \"file\": \"snapshots/games.snapshot\", \"help\": \"\"}]");
      resources.installPack("snapshots/games.snapshot");
      final Lobby_JavaDesktop lobby = lobby();
      assertEquals(List.of("All"), filtersOf(lobby));
      assertEquals("", lobby.card(0).entry());
      assertEquals("", lobby.traitsOf(0));
   }

   @Test
   void theTraitsOfADemoAreItsBackportLabelAndTheTitlesOfItsIcons() throws IOException {
      resources.installRun("music", ", \"backport\": \"full\", \"topics\": [\"demos\", \"smalltalk\"], \"playsAudioDAC\": true");
      assertEquals("Backport · Smalltalk · Demos · Sound", lobby().traitsOf(0));
   }

   @Test
   void theNoticeIsEmptyWhileThereAreDemosToShow() throws IOException {
      resources.installRun("games", "");
      assertEquals("", lobby().notice());
   }

   @Test
   void theNoticeSaysThatNoDemoHasTheSearchedText() throws IOException {
      resources.installRun("games", "");
      final Lobby_JavaDesktop lobby = lobby();
      lobby.search("weather");
      assertEquals("No demo has that text.", lobby.notice());
   }

   @Test
   void theNoticeSaysHowToGetTheDisksWhenNoDemoHasItsOwn() throws IOException {
      resources.writeRun("ivy", "{\"drive0\": \"ivy.dsk\"}");
      assertEquals("No demo has its disks yet. Run ./fetch-resources.sh and open Interim again.", lobby().notice());
   }

   @Test
   void theNoticeSaysWhichRunFilesCannotBeRead() throws IOException {
      resources.installRun("games", "");
      resources.writeRun("broken", "{\"drive0\": 7}");
      final String notice = lobby().notice();
      assertTrue(notice.contains("broken.json"), notice);
   }

}
