package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.*;
import java.io.*;
import java.nio.file.*;
import org.junit.jupiter.api.*;
import org.junit.jupiter.api.io.*;
import com.consultar.interim.host.lobby.*;
import com.consultar.interim.host.panels.*;

class LobbyCardPanel_JavaDesktopTest {

   private static final LobbyPage PAGE         = new LobbyPage(new PageSize(1100, 800));
   private static final LobbyPage COMPACT_PAGE = new LobbyPage(new PageSize(400, 800));
   private static final String    DESCRIPTION  = ", \"description\": \"Draw a ball and show it with the mouse how to bounce over the floor\"";

   @TempDir
   Path folder;

   private int chosen;

   private LobbyCardPanel_JavaDesktop card(final String fields) throws IOException {
      final LobbyResources resources = new LobbyResources(folder);
      resources.installRun("games", fields);
      resources.installScreenshot("games.png", Color.RED);
      final Lobby_JavaDesktop lobby = resources.lobby();
      return new LobbyCardPanel_JavaDesktop(lobby.card(0), lobby.traitsOf(0), PictureLoaderFake.AT_ONCE, () -> chosen++);
   }

   private static Painting paintingOf(final LobbyCardPanel_JavaDesktop card) {
      final LobbyCardShape shape = PAGE.cardShape(card.bodyHeightIn(PAGE));
      card.take(shape);
      card.setSize((int) shape.width(), (int) shape.height());
      return Painting.onWhite(card.getWidth(), card.getHeight(), card::paint);
   }

   @Test
   void aClickChoosesItsDemo() throws IOException {
      card("").doClick();
      assertEquals(1, chosen);
   }

   @Test
   void itsAccessibleNameIsTheNameOfTheDemo() throws IOException {
      assertEquals("games", card("").getAccessibleContext().getAccessibleName());
   }

   @Test
   void theDescriptionMakesItsBodyHigherButNotInACompactPage() throws IOException {
      final LobbyCardPanel_JavaDesktop plain     = card("");
      final LobbyCardPanel_JavaDesktop described = card(DESCRIPTION);
      assertTrue(described.bodyHeightIn(PAGE) > plain.bodyHeightIn(PAGE));
      assertEquals(plain.bodyHeightIn(COMPACT_PAGE), described.bodyHeightIn(COMPACT_PAGE));
   }

   @Test
   void theCommandFoundMakesItsBodyHigherUntilThereIsNone() throws IOException {
      final LobbyCardPanel_JavaDesktop card  = card("");
      final double                     plain = card.bodyHeightIn(PAGE);
      card.showCommand("Play Pinball");
      assertTrue(card.bodyHeightIn(PAGE) > plain);
      card.showCommand("");
      assertEquals(plain, card.bodyHeightIn(PAGE));
   }

   @Test
   void theScreenshotShowsAboveItsTextsAndDarkUnderThem() throws IOException {
      final LobbyCardPanel_JavaDesktop card     = card(DESCRIPTION + ", \"screenshot\": \"screenshots/games.png\"");
      final Painting                   painting = paintingOf(card);
      assertEquals(0xFF0000, painting.colorAt(card.getWidth() / 2, 10));
      final Color covered = new Color(painting.colorAt(4, card.getHeight() - 20));
      assertTrue(covered.getRed() > 60 && covered.getRed() < 120, covered.toString());
   }

   @Test
   void aDemoWithNoScreenshotSaysSo() throws IOException {
      final LobbyCardPanel_JavaDesktop card = card("");
      final Painting                   painting = paintingOf(card);
      assertEquals(0x23272E, painting.colorAt(card.getWidth() / 2, 10));
      assertTrue(painting.lightestIn(20, 20, card.getWidth() - 40, card.getHeight() / 2) > 0x80);
   }

}
