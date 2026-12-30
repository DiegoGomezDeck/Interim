package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.image.*;
import com.consultar.interim.host.room.*;

public class RoomPicture_JavaDesktop {

   private static final BufferedImage NO_IMAGE = null;

   private final RoomPainter_JavaDesktop       _painter;
   private final BackgroundPainter_JavaDesktop _background;
   private final RoomStage                     _stage;
   private BufferedImage                       _image = NO_IMAGE;
   private double                              _scale = 0;

   public RoomPicture_JavaDesktop(final RoomPainter_JavaDesktop painter, final BackgroundPainter_JavaDesktop background, final RoomStage stage) {
      _painter    = painter;
      _background = background;
      _stage      = stage;
   }

   public void stageChanged() {
      _image = NO_IMAGE;
   }

   BufferedImage image() {
      return _image;
   }

   private static int pixels(final int points, final double scale) {
      return (int) Math.ceil(points * scale);
   }

   private boolean isPaintedAt(final int width, final int height, final double scale) {
      return (_image != NO_IMAGE) && (_scale == scale) && (_image.getWidth() == pixels(width, scale)) && (_image.getHeight() == pixels(height, scale));
   }

   private void paintAt(final int width, final int height, final double scale) {
      _image = new BufferedImage(pixels(width, scale), pixels(height, scale), BufferedImage.TYPE_INT_RGB);
      _scale = scale;
      final Graphics2D graphics = _image.createGraphics();
      graphics.scale(scale, scale);
      paintTheRoom(graphics, width, height);
      graphics.dispose();
   }

   private void paintTheRoom(final Graphics2D graphics, final int width, final int height) {
      if (_stage.stop() == RoomStop.ALONE) {
         _background.paintColor(graphics, width, height);
         return;
      }
      _background.paint(graphics, width, height);
      _painter.paint(graphics, _stage);
   }

   public void paint(final Graphics2D graphics, final int width, final int height, final double scale) {
      if (!isPaintedAt(width, height, scale)) {
         paintAt(width, height, scale);
      }
      graphics.drawImage(_image, 0, 0, width, height, null);
   }

}
