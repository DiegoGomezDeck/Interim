package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.geom.*;
import java.util.List;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.room.*;

public class BoxPainter_JavaDesktop {

   static final Color INK = new Color(0x121417);

   static RoundRectangle2D roundedInside(final PageRect rect, final double inset, final double corner) {
      final double diameter = 2 * Math.max(0, corner - inset);
      return new RoundRectangle2D.Double(rect.minX() + inset, rect.minY() + inset, rect.width() - (2 * inset), rect.height() - (2 * inset), diameter, diameter);
   }

   private static void paintShadow(final Graphics2D graphics, final DrawnBox box) {
      final BoxShadow  shadow = box.shadow();
      final Graphics2D moved  = (Graphics2D) graphics.create();
      moved.translate(shadow.x(), shadow.y());
      new SoftShadow_JavaDesktop(shadow.blur(), BoxShadow.OPACITY).paint(moved, roundedInside(box.rect(), 0, box.corner()));
      moved.dispose();
   }

   private static void paintPiece(final Graphics2D graphics, final DrawnBox box) {
      final Shape shape = roundedInside(box.rect(), box.edge() / 2, box.corner());
      graphics.setColor(new Color(box.color()));
      graphics.fill(shape);
      if (box.edge() > 0) {
         graphics.setColor(INK);
         graphics.setStroke(new BasicStroke((float) box.edge()));
         graphics.draw(shape);
      }
   }

   public void paint(final Graphics2D graphics, final List<DrawnBox> boxes) {
      for (final DrawnBox box : boxes) {
         if (box.isAShadow()) {
            paintShadow(graphics, box);
         }
         else {
            paintPiece(graphics, box);
         }
      }
   }

}
