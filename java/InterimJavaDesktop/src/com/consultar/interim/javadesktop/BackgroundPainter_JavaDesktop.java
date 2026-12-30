package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.image.*;
import java.io.*;
import java.util.*;
import javax.imageio.*;
import com.consultar.interim.shared.*;

public class BackgroundPainter_JavaDesktop {

   private final Color                   _color;
   private final String                  _fit;
   private final Optional<BufferedImage> _image;

   public BackgroundPainter_JavaDesktop(final Background background, final String resources) {
      final BackgroundColor color = new BackgroundColor(background.color());
      _color = new Color(color.red(), color.green(), color.blue());
      _fit   = background.fit();
      _image = background.hasImage() ? imageIn(new File(resources, background.image())) : Optional.empty();
   }

   private static Optional<BufferedImage> imageIn(final File file) {
      try {
         return Optional.ofNullable(ImageIO.read(file));
      }
      catch (final IOException unreadable) {
         return Optional.empty();
      }
   }

   public void paint(final Graphics2D graphics, final int width, final int height) {
      paintColor(graphics, width, height);
      _image.ifPresent(image -> paintImage(graphics, image, width, height));
   }

   public void paintColor(final Graphics2D graphics, final int width, final int height) {
      graphics.setColor(_color);
      graphics.fillRect(0, 0, width, height);
   }

   private void paintImage(final Graphics2D graphics, final BufferedImage image, final int width, final int height) {
      if (Background.TILE.equals(_fit)) {
         tile(graphics, image, width, height);
         return;
      }
      final double widthScale  = (double) width / image.getWidth();
      final double heightScale = (double) height / image.getHeight();
      final double scale       = Background.FIT.equals(_fit) ? Math.min(widthScale, heightScale) : Math.max(widthScale, heightScale);
      final int    shownWidth  = (int) Math.round(image.getWidth() * scale);
      final int    shownHeight = (int) Math.round(image.getHeight() * scale);
      graphics.setRenderingHint(RenderingHints.KEY_INTERPOLATION, RenderingHints.VALUE_INTERPOLATION_BILINEAR);
      graphics.drawImage(image, (width - shownWidth) / 2, (height - shownHeight) / 2, shownWidth, shownHeight, null);
   }

   private static void tile(final Graphics2D graphics, final BufferedImage image, final int width, final int height) {
      for (int top = 0; top < height; top += image.getHeight()) {
         for (int left = 0; left < width; left += image.getWidth()) {
            graphics.drawImage(image, left, top, null);
         }
      }
   }

}
