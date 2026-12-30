package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.font.*;
import java.awt.geom.*;
import com.consultar.interim.host.panels.*;

public class NamePlate_JavaDesktop {

   private static final FontRenderContext SMOOTH    = new FontRenderContext(null, true, true);
   private static final Color             PLATE     = new Color(0x3A3F4A);
   private static final double            CORNER    = 4;
   private static final double            PADDING   = 5;
   private static final double            HEIGHT    = 16;
   private static final double            NAME_SIZE = 12;

   private final String _name;

   public NamePlate_JavaDesktop(final String name) {
      _name = name;
   }

   private static Font fontOf(final double size) {
      return new Font(Font.SANS_SERIF, Font.BOLD, 1).deriveFont((float) size);
   }

   static double widthOf(final String name, final double size) {
      return fontOf(size).getStringBounds(name, SMOOTH).getWidth();
   }

   void paintIn(final Graphics2D graphics, final double size, final Color color, final PageRect place) {
      final Font        font    = fontOf(size);
      final Rectangle2D written = font.getStringBounds(_name, SMOOTH);
      graphics.setFont(font);
      graphics.setColor(color);
      graphics.drawString(_name, (float) (place.midX() - (written.getWidth() / 2)), (float) (place.midY() - written.getCenterY()));
   }

   public void paint(final Graphics2D graphics, final double size, final PageRect place) {
      paintIn(graphics, size, BoxPainter_JavaDesktop.INK, place);
   }

   public void paintOnAPlate(final Graphics2D graphics, final double size, final PageRect place) {
      final double width = widthOf(_name, size) + (2 * PADDING);
      graphics.setColor(PLATE);
      graphics.fill(BoxPainter_JavaDesktop.roundedInside(new PageRect(place.midX() - (width / 2), place.minY(), width, place.height()), 0, CORNER));
      paintIn(graphics, size, Color.WHITE, place);
   }

   public void paintFrom(final Graphics2D graphics, final PagePoint leftMiddle) {
      paintOnAPlate(graphics, NAME_SIZE, new PageRect(leftMiddle.x(), leftMiddle.y() - (HEIGHT / 2), widthOf(_name, NAME_SIZE) + (2 * PADDING), HEIGHT));
   }

}
