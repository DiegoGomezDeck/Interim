package com.consultar.interim.javadesktop;

import java.awt.*;
import com.consultar.interim.host.panels.*;

public class StickerPainter_JavaDesktop {

   private static final Color  PAPER    = new Color(0xFBF9F2);
   private static final double EDGE     = 0.7;
   private static final double CORNER   = 2;
   private static final double SIDES    = 12;
   private static final String ELLIPSIS = "…";

   static String cut(final String name, final double size, final double width) {
      if (NamePlate_JavaDesktop.widthOf(name, size) <= width) {
         return name;
      }
      String kept = name;
      while (!kept.isEmpty() && NamePlate_JavaDesktop.widthOf(kept + ELLIPSIS, size) > width) {
         kept = kept.substring(0, kept.length() - 1);
      }
      return kept + ELLIPSIS;
   }

   public void paint(final Graphics2D graphics, final String name, final double size, final PageRect label) {
      final String written = cut(name, size, label.width() - SIDES);
      final double width   = Math.min(label.width(), NamePlate_JavaDesktop.widthOf(written, size) + SIDES);
      final Shape  sticker = BoxPainter_JavaDesktop.roundedInside(new PageRect(label.midX() - (width / 2), label.minY(), width, label.height()), EDGE / 2, CORNER);
      graphics.setColor(PAPER);
      graphics.fill(sticker);
      graphics.setColor(BoxPainter_JavaDesktop.INK);
      graphics.setStroke(new BasicStroke((float) EDGE));
      graphics.draw(sticker);
      new NamePlate_JavaDesktop(written).paint(graphics, size, label);
   }

}
