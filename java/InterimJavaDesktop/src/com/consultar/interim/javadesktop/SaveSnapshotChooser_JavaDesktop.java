package com.consultar.interim.javadesktop;

import java.awt.*;
import java.io.*;
import java.util.*;
import javax.swing.*;
import javax.swing.filechooser.*;
import com.consultar.interim.host.help.*;
import com.consultar.interim.platform.snapshots.*;

public class SaveSnapshotChooser_JavaDesktop {

   private static final String TITLE           = "Save a snapshot";
   private static final String SAVE            = "Save";
   private static final String EXTENSION       = ".snapshot";
   private static final String SNAPSHOTS       = "Snapshots of Interim";
   private static final String ASKED           = "Everything here as it was when you chose Save snapshot. To start from it use Open… in the Lobby, or give it to ./run-java-desktop.sh, or send it to someone.";
   private static final String DESCRIPTION     = "Description";
   private static final String AUTHOR          = "Author";
   private static final String ABOUT_NOTES     = "What this snapshot is and who made it, if you want to say it. They show when someone opens it.";
   private static final String DISKS           = "Disks";
   private static final String ABOUT_DISKS     = "Whole, as they are now. Without them the snapshot has only what changed in each disk, and opens only where Interim has the same disks.";
   private static final String ROMS            = "ROMs";
   private static final String ABOUT_ROMS      = "Those of its Altos. Without them the snapshot opens only where Interim has them.";
   private static final int    COLUMNS         = 24;
   private static final int    DESCRIBED_LINES = 3;
   private static final int    GAP             = 8;
   private static final int    WIDTH           = 900;
   private static final int    HEIGHT          = 600;

   private final JFileChooser _chooser     = new JFileChooser();
   private final JTextArea    _description = new JTextArea(DESCRIBED_LINES, COLUMNS);
   private final JTextField   _author      = new JTextField(COLUMNS);
   private final JCheckBox    _disks       = new JCheckBox(DISKS, true);
   private final JCheckBox    _roms        = new JCheckBox(ROMS, true);

   public SaveSnapshotChooser_JavaDesktop(final String proposal) {
      _chooser.setDialogTitle(TITLE);
      _chooser.setDialogType(JFileChooser.SAVE_DIALOG);
      _chooser.setApproveButtonText(SAVE);
      _chooser.setFileFilter(new FileNameExtensionFilter(SNAPSHOTS, EXTENSION.substring(1)));
      _chooser.setSelectedFile(new File(_chooser.getCurrentDirectory(), proposal + EXTENSION));
      _chooser.setAccessory(questions());
      _chooser.setPreferredSize(new Dimension(WIDTH, HEIGHT));
      _description.setLineWrap(true);
      _description.setWrapStyleWord(true);
   }

   private JComponent questions() {
      final JPanel questions = new JPanel();
      questions.setLayout(new BoxLayout(questions, BoxLayout.Y_AXIS));
      questions.setBorder(BorderFactory.createEmptyBorder(0, GAP, 0, 0));
      questions.add(about(ASKED));
      questions.add(labelled(DESCRIPTION, new JScrollPane(_description)));
      questions.add(labelled(AUTHOR, _author));
      questions.add(about(ABOUT_NOTES));
      questions.add(left(_disks));
      questions.add(about(ABOUT_DISKS));
      questions.add(left(_roms));
      questions.add(about(ABOUT_ROMS));
      questions.add(Box.createVerticalGlue());
      return questions;
   }

   private static JComponent about(final String text) {
      final JTextArea about = new JTextArea(text, 0, COLUMNS);
      about.setEditable(false);
      about.setFocusable(false);
      about.setOpaque(false);
      about.setLineWrap(true);
      about.setWrapStyleWord(true);
      about.setFont(UIManager.getFont("Label.font"));
      about.setBorder(BorderFactory.createEmptyBorder(0, 0, GAP, 0));
      return left(about);
   }

   private static JComponent labelled(final String label, final JComponent field) {
      final JPanel labelled = new JPanel(new BorderLayout());
      labelled.add(new JLabel(label), BorderLayout.NORTH);
      labelled.add(field, BorderLayout.CENTER);
      return left(labelled);
   }

   private static JComponent left(final JComponent component) {
      component.setAlignmentX(Component.LEFT_ALIGNMENT);
      return component;
   }

   public JFileChooser chooser() {
      return _chooser;
   }

   public JTextArea description() {
      return _description;
   }

   public JTextField author() {
      return _author;
   }

   public JCheckBox disks() {
      return _disks;
   }

   public JCheckBox roms() {
      return _roms;
   }

   public SnapshotContents contents() {
      return new SnapshotContents(_disks.isSelected(), _roms.isSelected(), new SnapshotNotes(_description.getText(), _author.getText()));
   }

   public String pathOf(final File chosen) {
      final String path = chosen.getPath();
      return path.endsWith(EXTENSION) ? path : path + EXTENSION;
   }

   public Optional<String> chosenIn(final Component window) {
      if (_chooser.showSaveDialog(window) != JFileChooser.APPROVE_OPTION) {
         return Optional.empty();
      }
      return Optional.of(pathOf(_chooser.getSelectedFile()));
   }

}
