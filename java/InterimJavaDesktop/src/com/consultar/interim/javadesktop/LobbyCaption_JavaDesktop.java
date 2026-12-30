package com.consultar.interim.javadesktop;

import java.awt.*;
import javax.swing.*;

public final class LobbyCaption_JavaDesktop extends JPanel {

   private static final long serialVersionUID = 1L;
   private static final int  GAP              = 8;
   private static final Font TITLE            = new Font(Font.SANS_SERIF, Font.BOLD, 20);
   private static final Font HELP             = new Font(Font.SANS_SERIF, Font.PLAIN, 15);

   public LobbyCaption_JavaDesktop(final String title, final String help) {
      super(new BorderLayout(GAP, 0));
      setOpaque(false);
      add(label(title, TITLE), BorderLayout.WEST);
      add(label(help, HELP), BorderLayout.CENTER);
      getAccessibleContext().setAccessibleName(title + ": " + help);
   }

   private static JLabel label(final String text, final Font font) {
      final JLabel label = new JLabel(text);
      label.setFont(font);
      label.setForeground(BoxPainter_JavaDesktop.INK);
      return label;
   }

}
