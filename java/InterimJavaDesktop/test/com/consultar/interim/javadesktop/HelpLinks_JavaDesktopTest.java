package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.host.help.*;

class HelpLinks_JavaDesktopTest {

   private static final String PAGE = "<!DOCTYPE html>\n<html class=\"ios\">\n<head>\n<style>html { background: transparent; }</style>\n</head>\n<body class=\"helpPanelPart helpText\">\n%s\n<script src=\"pressed-buttons.js\"></script>\n<script>\ndocument.addEventListener(\"click\", function(event) {});\n</script>\n</body>\n</html>\n";

   private static final class ListenerSpy implements HelpListener_JavaDesktop {

      final List<String> heard = new ArrayList<>();

      @Override
      public void type(final int machine, final String typed) {
         heard.add("type " + machine + " " + typed.replace("\r", "<CR>"));
      }

      @Override
      public void goToTheTurn(final int turn) {
         heard.add("turn " + turn);
      }

      @Override
      public void browse(final String site) {
         heard.add("browse " + site);
      }

   }

   private final ListenerSpy listener = new ListenerSpy();

   private static String pageWith(final String body) {
      return PAGE.formatted(body);
   }

   private static String hrefIn(final String html) {
      final int start = html.indexOf("href=\"") + "href=\"".length();
      return html.substring(start, html.indexOf('"', start));
   }

   @Test
   void itKeepsOnlyTheBodyOfThePageWithoutItsScriptsForSwingToShow() {
      assertEquals("<html><body>\n<p>Chat</p>\n\n\n</body></html>", HelpLinks_JavaDesktop.of(pageWith("<p>Chat</p>")));
   }

   @Test
   void aButtonThatTypesBecomesALinkThatTypesItsCommandOnItsAlto() {
      final String html = HelpLinks_JavaDesktop.of(pageWith(HelpHTML.buttonThatTypes("Chat/S/E", 1)));
      assertTrue(html.contains(">Type <code>Chat/S/E</code></a>"));
      HelpLinks_JavaDesktop.follow(hrefIn(html), listener);
      assertEquals(List.of("type 1 Chat/S/E<CR>"), listener.heard);
   }

   @Test
   void theQuotesAndSignsOfACommandArriveAsTheyAreTyped() {
      final String html = HelpLinks_JavaDesktop.of(pageWith(HelpHTML.buttonThatTypes(HelpHTML.escaped("Copy a.b<c \"d\" & e"), 0)));
      HelpLinks_JavaDesktop.follow(hrefIn(html), listener);
      assertEquals(List.of("type 0 Copy a.b<c \"d\" & e<CR>"), listener.heard);
   }

   @Test
   void aButtonOfATurnBecomesALinkToThatTurn() {
      final String html = HelpLinks_JavaDesktop.of(pageWith("<li><button type=\"button\" class=\"turn\" data-turn=\"1\" data-machine=\"0\">101: Chat, calls 102</button></li>"));
      assertTrue(html.contains(">101: Chat, calls 102</a></li>"));
      HelpLinks_JavaDesktop.follow(hrefIn(html), listener);
      assertEquals(List.of("turn 1"), listener.heard);
   }

   @Test
   void aLinkToASiteIsBrowsed() {
      HelpLinks_JavaDesktop.follow("https://en.wikipedia.org/wiki/Ethernet", listener);
      assertEquals(List.of("browse https://en.wikipedia.org/wiki/Ethernet"), listener.heard);
   }

   @Test
   void anyOtherLinkIsLeftAlone() {
      HelpLinks_JavaDesktop.follow("?room=chat", listener);
      assertEquals(List.of(), listener.heard);
   }

}
