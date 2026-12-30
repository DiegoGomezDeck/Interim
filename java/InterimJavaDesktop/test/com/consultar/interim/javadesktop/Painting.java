package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.image.*;
import java.util.function.*;
import java.util.stream.*;

class Painting {

   static final int WHITE = 0xFFFFFF;

   private static final int OPAQUE = 0xFF000000;

   private final BufferedImage _picture;

   private Painting(final int width, final int height) {
      _picture = new BufferedImage(width, height, BufferedImage.TYPE_INT_RGB);
   }

   static Painting onWhite(final int width, final int height, final Consumer<Graphics2D> painter) {
      final Painting   painting = new Painting(width, height);
      final Graphics2D graphics = painting._picture.createGraphics();
      graphics.setColor(Color.WHITE);
      graphics.fillRect(0, 0, width, height);
      painter.accept(SmoothGraphics_JavaDesktop.over(graphics));
      graphics.dispose();
      return painting;
   }

   int colorAt(final int x, final int y) {
      return _picture.getRGB(x, y) & ~OPAQUE;
   }

   int lightnessAt(final int x, final int y) {
      return colorAt(x, y) & 0xFF;
   }

   private IntStream lightnessesIn(final int x, final int y, final int width, final int height) {
      return IntStream.range(0, width * height).map(place -> lightnessAt(x + (place % width), y + (place / width)));
   }

   int darkestIn(final int x, final int y, final int width, final int height) {
      return lightnessesIn(x, y, width, height).min().orElseThrow();
   }

   int lightestIn(final int x, final int y, final int width, final int height) {
      return lightnessesIn(x, y, width, height).max().orElseThrow();
   }

   private IntStream placesOf(final int color, final int y) {
      return IntStream.range(0, _picture.getWidth()).filter(x -> colorAt(x, y) == color);
   }

   int firstOf(final int color, final int y) {
      return placesOf(color, y).min().orElseThrow();
   }

   int widthOf(final int color, final int y) {
      return (int) placesOf(color, y).count();
   }

}
