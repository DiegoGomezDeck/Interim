package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.image.*;
import java.io.*;
import javax.imageio.*;
import javax.swing.*;
import com.consultar.interim.host.lobby.*;
import com.consultar.interim.host.panels.*;

public class LobbyThumbnail_JavaDesktop {

   private static final Image NONE = new BufferedImage(1, 1, BufferedImage.TYPE_INT_ARGB);

   private final String                    _path;
   private final PictureLoader_JavaDesktop _loader;
   private final Runnable                  _onArrival;
   private Image                           _drawn      = NONE;
   private int                             _drawnWidth = 0;
   private boolean                         _isLoading  = false;

   public LobbyThumbnail_JavaDesktop(final String path, final PictureLoader_JavaDesktop loader, final Runnable onArrival) {
      _path      = path;
      _loader    = loader;
      _onArrival = onArrival;
   }

   private static BufferedImage read(final String path) {
      try {
         return ImageIO.read(new File(path));
      }
      catch (final IOException unreadable) {
         return null;
      }
   }

   private Image drawnIn(final int width) {
      final BufferedImage screenshot = read(_path);
      if (screenshot == null) {
         return NONE;
      }
      return new ImageIcon(screenshot.getScaledInstance(width, -1, Image.SCALE_SMOOTH)).getImage();
   }

   private void arrived(final Image drawn, final int width) {
      _drawn      = drawn;
      _drawnWidth = width;
      _isLoading  = false;
      _onArrival.run();
   }

   private Image imageIn(final int width) {
      if (width != _drawnWidth && !_isLoading) {
         _isLoading = true;
         _loader.load(() -> drawnIn(width), drawn -> arrived(drawn, width));
      }
      return _drawn;
   }

   public void paint(final Graphics2D graphics, final LobbyCardShape shape) {
      final Image image = imageIn((int) Math.round(shape.width() * graphics.getTransform().getScaleX()));
      if (image != NONE) {
         final PageSize size = shape.thumbnailOf(new PageSize(image.getWidth(null), image.getHeight(null)));
         graphics.drawImage(image, 0, 0, (int) size.width(), (int) size.height(), null);
      }
   }

}
