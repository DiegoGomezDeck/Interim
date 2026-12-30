package com.consultar.interim.javadesktop;

import java.awt.*;
import java.util.*;
import java.util.List;
import java.util.function.*;
import javax.swing.*;

public final class LobbyCards_JavaDesktop extends JPanel implements Scrollable {

   private static final long   serialVersionUID = 1L;
   private static final int    WHEEL_STEP       = 24;
   private static final String ROOMS            = "Rooms";
   private static final String ROOMS_HELP       = "Spaces with several Altos connected over Ethernet";
   private static final String RUNS             = "Runs";
   private static final String RUNS_HELP        = "One Alto";

   private final transient Lobby_JavaDesktop                _lobby;
   private final transient List<LobbyCardPanel_JavaDesktop> _cards  = new ArrayList<>();
   private final transient PictureLoader_JavaDesktop        _loader = new BackgroundPictureLoader_JavaDesktop();
   private final LobbyCaption_JavaDesktop                   _rooms  = new LobbyCaption_JavaDesktop(ROOMS, ROOMS_HELP);
   private final LobbyCaption_JavaDesktop                   _runs   = new LobbyCaption_JavaDesktop(RUNS, RUNS_HELP);

   public LobbyCards_JavaDesktop(final Lobby_JavaDesktop lobby, final Consumer<String> onChoice) {
      super(new LobbyCardsLayout_JavaDesktop());
      _lobby = lobby;
      setBackground(LobbyPalette_JavaDesktop.BEIGE);
      add(_rooms);
      addCards(0, lobby.roomCount(), onChoice);
      add(_runs);
      addCards(lobby.roomCount(), lobby.size(), onChoice);
      showSelection();
   }

   private void addCards(final int first, final int end, final Consumer<String> onChoice) {
      for (int demo = first; demo < end; demo++) {
         final String                     argument = _lobby.argumentOf(demo);
         final LobbyCardPanel_JavaDesktop card     = new LobbyCardPanel_JavaDesktop(_lobby.card(demo), _lobby.traitsOf(demo), _loader, () -> onChoice.accept(argument));
         _cards.add(card);
         add(card);
      }
   }

   public void showSelection() {
      for (int demo = 0; demo < _cards.size(); demo++) {
         _cards.get(demo).setVisible(_lobby.shows(demo));
         _cards.get(demo).showCommand(_lobby.commandFoundIn(demo));
      }
      _rooms.setVisible(_lobby.titlesTheRooms());
      _runs.setVisible(_lobby.titlesTheRuns());
      scrollRectToVisible(new Rectangle(0, 0, 1, 1));
      revalidate();
      repaint();
   }

   @Override
   public Dimension getPreferredSize() {
      return getLayout().preferredLayoutSize(this);
   }

   @Override
   public Dimension getPreferredScrollableViewportSize() {
      return getPreferredSize();
   }

   @Override
   public int getScrollableUnitIncrement(final Rectangle visible, final int orientation, final int direction) {
      return WHEEL_STEP;
   }

   @Override
   public int getScrollableBlockIncrement(final Rectangle visible, final int orientation, final int direction) {
      return visible.height;
   }

   @Override
   public boolean getScrollableTracksViewportWidth() {
      return true;
   }

   @Override
   public boolean getScrollableTracksViewportHeight() {
      return false;
   }

}
