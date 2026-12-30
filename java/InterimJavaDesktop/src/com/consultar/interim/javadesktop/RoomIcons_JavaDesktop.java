package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.geom.*;

public final class RoomIcons_JavaDesktop {

   public static final Shape CARD  = lines(6, 9, 12, 15, 18, 9);
   public static final Shape ALONE = joined(lines(4, 10, 4, 4, 10, 4), lines(20, 14, 20, 20, 14, 20), lines(4, 4, 11, 11), lines(20, 20, 13, 13));
   public static final Shape ROOM  = joined(lines(11, 5, 11, 11, 5, 11), lines(13, 19, 13, 13, 19, 13), lines(4, 4, 11, 11), lines(20, 20, 13, 13));
   public static final Shape PANEL = joined(new RoundRectangle2D.Double(3, 5, 18, 14, 5, 5), lines(14.5, 5, 14.5, 19), lines(17, 9, 18.5, 9), lines(17, 12, 18.5, 12));

   private RoomIcons_JavaDesktop() {
   }

   private static Shape lines(final double... points) {
      final Path2D.Double path = new Path2D.Double();
      path.moveTo(points[0], points[1]);
      for (int point = 2; point < points.length; point += 2) {
         path.lineTo(points[point], points[point + 1]);
      }
      return path;
   }

   private static Shape joined(final Shape... shapes) {
      final Path2D.Double path = new Path2D.Double();
      for (final Shape shape : shapes) {
         path.append(shape, false);
      }
      return path;
   }

}
