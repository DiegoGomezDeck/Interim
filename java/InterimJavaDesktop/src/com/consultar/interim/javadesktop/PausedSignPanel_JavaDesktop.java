package com.consultar.interim.javadesktop;

import java.awt.*;
import javax.swing.*;

public class PausedSignPanel_JavaDesktop extends JPanel {

   private static final long  serialVersionUID = 1L;
   private static final int   CORNER           = 28;
   private static final Color VEIL             = new Color(0, 0, 0, 204);

   @Override
   public boolean isOpaque() {
      return false;
   }

   @Override
   protected void paintComponent(final Graphics graphics) {
      graphics.setColor(VEIL);
      graphics.fillRoundRect(0, 0, getWidth(), getHeight(), CORNER, CORNER);
   }

}
