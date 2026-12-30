package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.*;
import java.awt.event.*;
import java.io.*;
import java.nio.file.*;
import java.util.ArrayList;
import java.util.List;
import java.util.stream.*;
import javax.swing.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;

class LobbyPanel_JavaDesktopTest {

   @TempDir
   Path folder;

   private static final String OPEN = "the file asked for";

   private final List<String> chosen = new ArrayList<>();

   private LobbyResources resources;

   @BeforeEach
   void makeTheResources() throws IOException {
      resources = new LobbyResources(folder);
      resources.installRun("draw", ", \"featured\": true, \"topics\": [\"office\"]");
      resources.installRun("games", ", \"topics\": [\"games\"], \"commands\": [{\"label\": \"Play Pinball\", \"text\": \"pinball\"}]");
      resources.installRun("music", ", \"featured\": true, \"topics\": [\"demos\"], \"description\": \"An organ of four voices\"");
   }

   private LobbyPanel_JavaDesktop panel(final int width, final int height) {
      final LobbyPanel_JavaDesktop panel = new LobbyPanel_JavaDesktop(resources.lobby(), chosen::add, () -> chosen.add(OPEN));
      layOut(panel, width, height);
      return panel;
   }

   private static void layOut(final LobbyPanel_JavaDesktop panel, final int width, final int height) {
      panel.setSize(width, height);
      layOutAll(panel);
   }

   private static void layOutAll(final Container container) {
      container.doLayout();
      for (final Component component : container.getComponents()) {
         if (component instanceof Container) {
            layOutAll((Container) component);
         }
      }
   }

   private static <T> Stream<T> partsOf(final Container container, final Class<T> kind) {
      return Stream.of(container.getComponents()).flatMap(part -> Stream.concat(kind.isInstance(part) ? Stream.of(kind.cast(part)) : Stream.empty(), part instanceof Container ? partsOf((Container) part, kind) : Stream.empty()));
   }

   private static List<LobbyCardPanel_JavaDesktop> cardsIn(final LobbyPanel_JavaDesktop panel) {
      return partsOf(panel, LobbyCardPanel_JavaDesktop.class).filter(Component::isVisible).collect(Collectors.toList());
   }

   private static List<String> namesIn(final LobbyPanel_JavaDesktop panel) {
      return cardsIn(panel).stream().map(card -> card.getAccessibleContext().getAccessibleName()).collect(Collectors.toList());
   }

   private static JToggleButton filter(final LobbyPanel_JavaDesktop panel, final String title) {
      return partsOf(panel, JToggleButton.class).filter(button -> button.getText().equals(title)).findFirst().orElseThrow();
   }

   private static JTextField searchIn(final LobbyPanel_JavaDesktop panel) {
      return partsOf(panel, JTextField.class).findFirst().orElseThrow();
   }

   @Test
   void itOpensWithTheHighlightsAndTheirFilterPressed() {
      final LobbyPanel_JavaDesktop panel = panel(1100, 800);
      assertEquals(List.of("draw", "music"), namesIn(panel));
      assertTrue(filter(panel, "Highlights").isSelected());
   }

   @Test
   void aFilterShowsItsDemos() {
      final LobbyPanel_JavaDesktop panel = panel(1100, 800);
      filter(panel, "Games").doClick();
      assertEquals(List.of("games"), namesIn(panel));
      assertFalse(filter(panel, "Highlights").isSelected());
   }

   @Test
   void aSearchLooksInAllTheDemosAndItsFilterIsPressed() {
      final LobbyPanel_JavaDesktop panel = panel(1100, 800);
      searchIn(panel).setText("pinball");
      assertEquals(List.of("games"), namesIn(panel));
      assertTrue(filter(panel, "All").isSelected());
   }

   @Test
   void theHighlightsForgetTheSearch() {
      final LobbyPanel_JavaDesktop panel = panel(1100, 800);
      searchIn(panel).setText("pinball");
      filter(panel, "Highlights").doClick();
      assertEquals("", searchIn(panel).getText());
      assertEquals(List.of("draw", "music"), namesIn(panel));
   }

   @Test
   void aSearchThatFindsNothingSaysSo() {
      final LobbyPanel_JavaDesktop panel = panel(1100, 800);
      searchIn(panel).setText("weather");
      assertTrue(partsOf(panel, JTextArea.class).anyMatch(notice -> notice.isVisible() && notice.getText().equals("No demo has that text.")));
      searchIn(panel).setText("");
      assertTrue(partsOf(panel, JTextArea.class).noneMatch(Component::isVisible));
   }

   @Test
   void aClickOnACardChoosesTheArgumentThatOpensIt() {
      cardsIn(panel(1100, 800)).get(1).doClick();
      assertEquals(List.of("music"), chosen);
   }

   @Test
   void theCardsOfARowAreEquallyHighAndSideBySide() {
      final List<LobbyCardPanel_JavaDesktop> cards = cardsIn(panel(1100, 800));
      assertEquals(cards.get(0).getY(), cards.get(1).getY());
      assertEquals(cards.get(0).getHeight(), cards.get(1).getHeight());
      assertEquals(cards.get(0).getX() + cards.get(0).getWidth() + 20, cards.get(1).getX());
   }

   @Test
   void theSmallCardsOfALowWindowGrowWhenTheWindowIsOnlyMadeHigher() {
      final LobbyPanel_JavaDesktop panel = new LobbyPanel_JavaDesktop(resources.lobby(), chosen::add, () -> chosen.add(OPEN));
      panel.addNotify();
      panel.setSize(1100, 400);
      panel.validate();
      assertTrue(cardsIn(panel).get(0).getWidth() < 240);
      panel.setSize(1100, 800);
      panel.validate();
      assertTrue(cardsIn(panel).get(0).getWidth() >= 240);
   }

   @Test
   void aNarrowWindowHasFewerColumns() {
      final LobbyPanel_JavaDesktop           panel = panel(300, 800);
      final List<LobbyCardPanel_JavaDesktop> cards = cardsIn(panel);
      assertEquals(cards.get(0).getX(), cards.get(1).getX());
      assertTrue(cards.get(1).getY() >= cards.get(0).getY() + cards.get(0).getHeight());
      layOut(panel, 1100, 800);
      assertEquals(cards.get(0).getY(), cards.get(1).getY());
   }

   @Test
   void theFiltersGoOnInAnotherRowWhenTheyDoNotFit() {
      final LobbyPanel_JavaDesktop panel = panel(1100, 800);
      assertEquals(filter(panel, "All").getY(), filter(panel, "Demos").getY());
      layOut(panel, 300, 800);
      final JToggleButton last = filter(panel, "Demos");
      assertTrue(last.getY() > filter(panel, "All").getY());
      assertTrue(last.getY() + last.getHeight() <= last.getParent().getHeight());
   }

   private static List<String> captionsIn(final LobbyPanel_JavaDesktop panel) {
      return partsOf(panel, LobbyCaption_JavaDesktop.class).filter(Component::isVisible).map(caption -> caption.getAccessibleContext().getAccessibleName()).collect(Collectors.toList());
   }

   @Test
   void roomsAndRunsAreUnderTheirTitlesEachInRowsOfItsOwn() throws IOException {
      resources.installRoom("network-chat", ", \"featured\": true");
      final LobbyPanel_JavaDesktop           panel    = panel(1100, 800);
      final List<LobbyCardPanel_JavaDesktop> cards    = cardsIn(panel);
      final List<LobbyCaption_JavaDesktop>   captions = partsOf(panel, LobbyCaption_JavaDesktop.class).collect(Collectors.toList());
      assertEquals(List.of("network-chat", "draw", "music"), namesIn(panel));
      assertEquals(List.of("Rooms: Spaces with several Altos connected over Ethernet", "Runs: One Alto"), captionsIn(panel));
      assertTrue(captions.get(0).getY() + captions.get(0).getHeight() <= cards.get(0).getY());
      assertTrue(cards.get(0).getY() + cards.get(0).getHeight() <= captions.get(1).getY());
      assertTrue(captions.get(1).getY() + captions.get(1).getHeight() <= cards.get(1).getY());
      assertEquals(cards.get(0).getX(), cards.get(1).getX());
   }

   @Test
   void theTitleOfTheRunsGoesWithTheirLastCard() throws IOException {
      resources.installRoom("network-chat", ", \"featured\": true");
      final LobbyPanel_JavaDesktop panel = panel(1100, 800);
      searchIn(panel).setText("chat");
      assertEquals(List.of("network-chat"), namesIn(panel));
      assertEquals(List.of("Rooms: Spaces with several Altos connected over Ethernet"), captionsIn(panel));
   }

   @Test
   void itsLastToolOpensAFileOfTheComputerAsTheLobbyOfTheWebAndOfIOSDo() {
      final LobbyPanel_JavaDesktop panel = panel(1100, 800);
      final Container              tools = searchIn(panel).getParent();
      final JButton                open  = (JButton) tools.getComponent(tools.getComponentCount() - 1);
      assertEquals("Open…", open.getText());
      assertEquals("Open a snapshot or a disk pack from your computer", open.getToolTipText());
      open.doClick();
      assertEquals(List.of(OPEN), chosen);
   }

   @Test
   void theCardsFollowTheFingersOnTheTrackpad() {
      final JScrollPane scroll = partsOf(panel(300, 400), JScrollPane.class).findFirst().orElseThrow();
      scroll.dispatchEvent(new MouseWheelEvent(scroll, MouseEvent.MOUSE_WHEEL, 0, 0, 0, 0, 0, 0, 0, false, MouseWheelEvent.WHEEL_UNIT_SCROLL, 1, 0, 0.4));
      assertEquals(4, scroll.getVerticalScrollBar().getValue());
   }

}
