package com.consultar.interim.javadesktop;

import java.awt.*;
import java.util.*;
import java.util.function.*;
import javax.swing.*;
import javax.swing.event.*;
import com.consultar.interim.host.room.*;

public final class LobbyPanel_JavaDesktop extends JPanel {

   private static final long   serialVersionUID = 1L;
   private static final String SEARCH           = "Search the demos";
   private static final String OPEN             = "Open…";
   private static final String ABOUT_OPEN       = "Open a snapshot or a disk pack from your computer";
   private static final int    SEARCH_COLUMNS   = 20;
   private static final int    NOTICE_MARGIN    = 12;

   private final transient Lobby_JavaDesktop          _lobby;
   private final transient Map<String, JToggleButton> _filters = new LinkedHashMap<>();
   private final LobbyCards_JavaDesktop               _cards;
   private final JTextField                           _search  = new JTextField(SEARCH_COLUMNS);
   private final JTextArea                            _notice  = new JTextArea();

   public LobbyPanel_JavaDesktop(final Lobby_JavaDesktop lobby, final Consumer<String> onChoice, final Runnable onOpen) {
      super(new BorderLayout());
      _lobby = lobby;
      _cards = new LobbyCards_JavaDesktop(lobby, onChoice);
      add(tools(onOpen), BorderLayout.NORTH);
      add(scrolling(_cards), BorderLayout.CENTER);
      add(notice(), BorderLayout.SOUTH);
      showSelection();
   }

   private JPanel tools(final Runnable onOpen) {
      final JPanel      tools   = new JPanel(new LobbyToolsLayout_JavaDesktop());
      final ButtonGroup filters = new ButtonGroup();
      tools.setBackground(LobbyPalette_JavaDesktop.BEIGE);
      tools.add(search());
      for (final LobbyIcon filter : _lobby.filters()) {
         final JToggleButton button = filterButton(filter);
         filters.add(button);
         tools.add(button);
      }
      tools.add(openButton(onOpen));
      return tools;
   }

   private static JButton openButton(final Runnable onOpen) {
      final JButton button = new JButton(OPEN);
      button.setToolTipText(ABOUT_OPEN);
      button.setOpaque(false);
      button.addActionListener(event -> onOpen.run());
      return button;
   }

   private JTextField search() {
      _search.setToolTipText(SEARCH);
      _search.getAccessibleContext().setAccessibleName(SEARCH);
      _search.getDocument().addDocumentListener(new DocumentListener() {

         @Override
         public void insertUpdate(final DocumentEvent event) {
            searchTheText();
         }

         @Override
         public void removeUpdate(final DocumentEvent event) {
            searchTheText();
         }

         @Override
         public void changedUpdate(final DocumentEvent event) {
            searchTheText();
         }

      });
      return _search;
   }

   private JToggleButton filterButton(final LobbyIcon filter) {
      final JToggleButton button = new JToggleButton(filter.title());
      button.setOpaque(false);
      button.addActionListener(event -> choose(filter.name()));
      _filters.put(filter.name(), button);
      return button;
   }

   private static JScrollPane scrolling(final JComponent cards) {
      final JScrollPane scroll = SmoothWheel_JavaDesktop.on(new JScrollPane(cards, ScrollPaneConstants.VERTICAL_SCROLLBAR_ALWAYS, ScrollPaneConstants.HORIZONTAL_SCROLLBAR_NEVER));
      scroll.setBorder(BorderFactory.createEmptyBorder());
      scroll.getViewport().setBackground(LobbyPalette_JavaDesktop.BEIGE);
      return scroll;
   }

   private JTextArea notice() {
      _notice.setEditable(false);
      _notice.setLineWrap(true);
      _notice.setWrapStyleWord(true);
      _notice.setBackground(LobbyPalette_JavaDesktop.BEIGE);
      _notice.setBorder(BorderFactory.createEmptyBorder(NOTICE_MARGIN, NOTICE_MARGIN, NOTICE_MARGIN, NOTICE_MARGIN));
      return _notice;
   }

   private void choose(final String filter) {
      _lobby.choose(filter);
      if (!_search.getText().equals(_lobby.text())) {
         _search.setText(_lobby.text());
      }
      showSelection();
   }

   private void searchTheText() {
      _lobby.search(_search.getText());
      showSelection();
   }

   private void showSelection() {
      if (_filters.containsKey(_lobby.filter())) {
         _filters.get(_lobby.filter()).setSelected(true);
      }
      _cards.showSelection();
      _notice.setText(_lobby.notice());
      _notice.setVisible(!_lobby.notice().isEmpty());
   }

}
