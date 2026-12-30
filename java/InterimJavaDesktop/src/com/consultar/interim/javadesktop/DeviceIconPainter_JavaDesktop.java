package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.geom.*;
import java.util.List;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.room.*;

public class DeviceIconPainter_JavaDesktop {

   private static final double SIDE  = 26;
   private static final double SCALE = SIDE / DeviceIcon.SIDE;
   private static final Stroke LINE  = new BasicStroke(1.7f, BasicStroke.CAP_ROUND, BasicStroke.JOIN_ROUND);

   private static Path2D pathOf(final List<PagePoint> line) {
      final Path2D path = new Path2D.Double();
      path.moveTo(line.get(0).x(), line.get(0).y());
      for (final PagePoint point : line) {
         path.lineTo(point.x(), point.y());
      }
      return path;
   }

   public void paint(final Graphics2D graphics, final DeviceKind kind, final PageRect place) {
      final Graphics2D inPlace = (Graphics2D) graphics.create();
      inPlace.translate(place.midX() - (SIDE / 2), place.midY() - (SIDE / 2));
      inPlace.scale(SCALE, SCALE);
      inPlace.setColor(BoxPainter_JavaDesktop.INK);
      inPlace.setStroke(LINE);
      for (final List<PagePoint> line : DeviceIcon.of(kind)) {
         inPlace.draw(pathOf(line));
      }
      inPlace.dispose();
   }

}
