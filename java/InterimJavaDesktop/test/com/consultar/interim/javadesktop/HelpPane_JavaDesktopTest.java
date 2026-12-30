package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import javax.swing.event.*;
import org.junit.jupiter.api.*;

class HelpPane_JavaDesktopTest {

   private final List<String>             heard    = new ArrayList<>();
   private final HelpListener_JavaDesktop listener = new HelpListener_JavaDesktop() {

      @Override
      public void type(final int machine, final String typed) {
         heard.add("type " + machine + " " + typed);
      }

      @Override
      public void goToTheTurn(final int turn) {
         heard.add("turn " + turn);
      }

      @Override
      public void browse(final String site) {
         heard.add("browse " + site);
      }

   };

   private static String textOf(final HelpPane_JavaDesktop pane) {
      return pane.getDocument().getLength() == 0 ? "" : pane.getText().replaceAll("<[^>]*>", "").replaceAll("\\s+", " ").trim();
   }

   @Test
   void itShowsTheHtmlItIsGivenAndCannotBeEdited() {
      final HelpPane_JavaDesktop pane = new HelpPane_JavaDesktop(listener);
      pane.show("<html><body><p>Chat was the Alto's terminal program.</p></body></html>");
      assertEquals("Chat was the Alto's terminal program.", textOf(pane));
      assertFalse(pane.isEditable());
   }

   @Test
   void aClickedLinkIsFollowedByTheHelpLinks() {
      final HelpPane_JavaDesktop pane = new HelpPane_JavaDesktop(listener);
      pane.fireHyperlinkUpdate(new HyperlinkEvent(pane, HyperlinkEvent.EventType.ACTIVATED, null, "turn:3"));
      pane.fireHyperlinkUpdate(new HyperlinkEvent(pane, HyperlinkEvent.EventType.ENTERED, null, "turn:4"));
      assertEquals(List.of("turn 3"), heard);
   }

}
