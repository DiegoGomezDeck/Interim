package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.image.*;

public class SoftShadow_JavaDesktop {

   private static final int DEVIATIONS_SEEN = 3;

   private final int    _reach;
   private final Kernel _across;
   private final Kernel _down;
   private final float  _opacity;

   public SoftShadow_JavaDesktop(final double deviation, final double opacity) {
      final float[] weights = weightsOf(deviation);
      _reach   = weights.length / 2;
      _across  = new Kernel(weights.length, 1, weights);
      _down    = new Kernel(1, weights.length, weights);
      _opacity = (float) opacity;
   }

   private static float[] weightsOf(final double deviation) {
      final int      reach = (int) Math.ceil(DEVIATIONS_SEEN * deviation);
      final double[] curve = new double[(2 * reach) + 1];
      double         total = 0;
      for (int place = 0; place < curve.length; place++) {
         curve[place]  = Math.exp(-Math.pow((place - reach) / deviation, 2) / 2);
         total        += curve[place];
      }
      final float[] weights = new float[curve.length];
      for (int place = 0; place < curve.length; place++) {
         weights[place] = (float) (curve[place] / total);
      }
      return weights;
   }

   private Rectangle placeOf(final Shape shape) {
      final Rectangle place = shape.getBounds();
      place.grow(2 * _reach, 2 * _reach);
      return place;
   }

   private static BufferedImage silhouetteOf(final Shape shape, final Rectangle place) {
      final BufferedImage silhouette = new BufferedImage(place.width, place.height, BufferedImage.TYPE_INT_ARGB_PRE);
      final Graphics2D    graphics   = SmoothGraphics_JavaDesktop.over(silhouette.createGraphics());
      graphics.translate(-place.x, -place.y);
      graphics.setColor(Color.BLACK);
      graphics.fill(shape);
      graphics.dispose();
      return silhouette;
   }

   private static BufferedImage blurred(final BufferedImage picture, final Kernel kernel) {
      return new ConvolveOp(kernel, ConvolveOp.EDGE_ZERO_FILL, null).filter(picture, null);
   }

   public void paint(final Graphics2D graphics, final Shape shape) {
      final Rectangle     place  = placeOf(shape);
      final BufferedImage shadow = blurred(blurred(silhouetteOf(shape, place), _across), _down);
      final Graphics2D    faint  = (Graphics2D) graphics.create();
      faint.setComposite(AlphaComposite.SrcOver.derive(_opacity));
      faint.setRenderingHint(RenderingHints.KEY_INTERPOLATION, RenderingHints.VALUE_INTERPOLATION_BILINEAR);
      faint.drawImage(shadow, place.x, place.y, null);
      faint.dispose();
   }

}
