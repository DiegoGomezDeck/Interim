package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.*;
import java.util.*;
import java.util.List;
import org.junit.jupiter.api.*;

class RoomSidePanel_JavaDesktopTest {

   private static final String RESOURCES = System.getProperty("interim.resources", "../../resources");

   private final List<String> asked = new ArrayList<>();

   private final AltoCardControls_JavaDesktop controls = new AltoCardControls_JavaDesktop() {

      @Override
      public void toggleAlone(final int machine) {
      }

      @Override
      public void askForPower(final boolean on, final int machine) {
      }

      @Override
      public void openSheets(final int machine) {
      }

   };

   private final HelpListener_JavaDesktop listener = new HelpListener_JavaDesktop() {

      @Override
      public void type(final int machine, final String typed) {
      }

      @Override
      public void goToTheTurn(final int turn) {
      }

      @Override
      public void browse(final String site) {
      }

   };

   private RoomSidePanel_JavaDesktop panelOf(final String name) {
      final RunArgument_JavaDesktop argument = RunArgument_JavaDesktop.of(name, RESOURCES);
      final RoomHelp_JavaDesktop    help     = new RoomHelp_JavaDesktop(new RunFolderFiles_JavaDesktop(RESOURCES + "/help"), argument);
      final RoomSidePanel_JavaDesktop panel    = new RoomSidePanel_JavaDesktop(argument.room(), help, controls, listener);
      panel.whenOpenedOrClosed(isOpen -> asked.add(isOpen ? "open" : "close"));
      return panel;
   }

   @Test
   void itIsHeadedByTheNameOfTheRoomAndItsCloseButtonAsTheWebsPanel() {
      final RoomSidePanel_JavaDesktop panel = panelOf("network-chat");
      assertEquals(RunArgument_JavaDesktop.of("network-chat", RESOURCES).room().name(), panel.nameLabel().getText());
      assertFalse(panel.isOpen());
      panel.toggleThePanel(null);
      panel.closeButton().doClick();
      assertFalse(panel.isOpen());
      assertEquals(List.of("open", "close"), asked);
   }

   @Test
   void thePanelButtonOpensItOnTheCardOfTheFocusedAltoAndClosesIt() {
      final RoomSidePanel_JavaDesktop panel = panelOf("network-chat");
      panel.toggleThePanel(1);
      assertTrue(panel.isOpen());
      assertEquals(1, panel.cardShown());
      assertTrue(panel.card(1).turnPart().isVisible());
      panel.toggleThePanel(1);
      assertFalse(panel.isOpen());
   }

   @Test
   void theNameOfATitleBarOpensTheCardOfItsAltoAndAgainClosesIt() {
      final RoomSidePanel_JavaDesktop panel = panelOf("network-chat");
      panel.toggleCard(0);
      assertTrue(panel.isOpen());
      assertEquals(0, panel.cardShown());
      panel.toggleCard(1);
      assertEquals(1, panel.cardShown());
      assertTrue(panel.isOpen());
      panel.toggleCard(1);
      assertFalse(panel.isOpen());
      assertEquals(List.of("open", "close"), asked);
   }

   @Test
   void theCardShownFollowsTheFocusToAnotherAlto() {
      final RoomSidePanel_JavaDesktop panel = panelOf("network-chat");
      panel.toggleCard(0);
      panel.followTheFocus(1);
      assertEquals(1, panel.cardShown());
      panel.followTheFocus(null);
      assertEquals(1, panel.cardShown());
   }

   @Test
   void itShowsNoCardUntilAskedAndThenOnlyTheCardOfThatAlto() {
      final RoomSidePanel_JavaDesktop panel = panelOf("network-chat");
      assertNull(panel.cardShown());
      assertFalse(panel.card(0).isVisible());
      panel.showCardOf(1);
      assertEquals(1, panel.cardShown());
      assertTrue(panel.card(1).isVisible());
      assertFalse(panel.card(0).isVisible());
      panel.showCardOf(0);
      assertFalse(panel.card(1).isVisible());
   }

   @Test
   void underTheCardItHasTheInfoAndTheHelpOfTheRoomAndUsingInterimFolded() {
      final RoomSidePanel_JavaDesktop panel = panelOf("network-chat");
      assertEquals(List.of("▾ Description", "▾ Help", "▸ Using Interim"), panel.roomParts());
   }

   @Test
   void aTurnOpensThePanelOnTheCardOfItsAltoAndKeepsItOpen() {
      final RoomSidePanel_JavaDesktop panel = panelOf("network-chat");
      panel.openOnTheCardOf(1);
      panel.openOnTheCardOf(1);
      assertTrue(panel.isOpen());
      assertEquals(1, panel.cardShown());
      assertEquals(List.of("open"), asked);
   }

   @Test
   void inItsScrollPaneItIsAsWideAsThePaneAndItsHelpWrapsToItAsTheWebsPanel() {
      final RoomSidePanel_JavaDesktop panel = panelOf("network-chat");
      assertTrue(panel.getScrollableTracksViewportWidth());
      assertFalse(panel.getScrollableTracksViewportHeight());
   }

   private static void layOut(final Container container) {
      container.doLayout();
      for (final Component part : container.getComponents()) {
         if (part instanceof final Container inner) {
            layOut(inner);
         }
      }
   }

   @Test
   void itsCloseButtonIsAsSmallAsTheWebsAndNotAsHighAsTheHeader() {
      final RoomSidePanel_JavaDesktop panel = panelOf("network-chat");
      panel.setSize(400, 4000);
      layOut(panel);
      assertEquals(44, panel.closeButton().getHeight());
   }

}
