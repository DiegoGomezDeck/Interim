package com.consultar.interim.javadesktop;

import java.util.function.*;
import javax.swing.*;
import javax.swing.filechooser.*;

public class LobbyWindow_JavaDesktop {

   private static final String TITLE      = "Interim Alto Lobby";
   private static final String OPEN       = "Open";
   private static final String FILES      = "Snapshots and disk packs";
   private static final String SNAPSHOT   = "snapshot";
   private static final String PACK       = "dsk";
   private static final String NOT_OPENED = "Not opened";
   private static final int    WIDTH      = 1100;
   private static final int    HEIGHT     = 800;

   private final JFrame                       _window  = new JFrame(TITLE);
   private final JFileChooser                 _chooser = new JFileChooser();
   private final BiConsumer<String, Runnable> _onChoice;

   public LobbyWindow_JavaDesktop(final Lobby_JavaDesktop lobby, final BiConsumer<String, Runnable> onChoice) {
      _onChoice = onChoice;
      _chooser.setDialogTitle(OPEN);
      _chooser.setFileFilter(new FileNameExtensionFilter(FILES, SNAPSHOT, PACK));
      _window.setDefaultCloseOperation(WindowConstants.EXIT_ON_CLOSE);
      _window.add(new LobbyPanel_JavaDesktop(lobby, this::open, this::askForAFile));
      _window.setSize(WIDTH, HEIGHT);
      _window.setLocationRelativeTo(null);
      show();
   }

   private void show() {
      _window.setVisible(true);
   }

   private void askForAFile() {
      if (_chooser.showOpenDialog(_window) == JFileChooser.APPROVE_OPTION) {
         open(_chooser.getSelectedFile().getPath());
      }
   }

   private void open(final String argument) {
      try {
         _onChoice.accept(argument, this::show);
         _window.setVisible(false);
      }
      catch (final IllegalStateException refused) {
         JOptionPane.showMessageDialog(_window, refused.getMessage(), NOT_OPENED, JOptionPane.WARNING_MESSAGE);
      }
   }

}
