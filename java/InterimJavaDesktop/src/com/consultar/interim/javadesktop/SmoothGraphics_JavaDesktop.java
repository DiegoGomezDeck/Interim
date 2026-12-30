package com.consultar.interim.javadesktop;

import java.awt.*;

public class SmoothGraphics_JavaDesktop {

   public static Graphics2D over(final Graphics graphics) {
      final Graphics2D smooth = (Graphics2D) graphics.create();
      smooth.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);
      smooth.setRenderingHint(RenderingHints.KEY_STROKE_CONTROL, RenderingHints.VALUE_STROKE_PURE);
      smooth.setRenderingHint(RenderingHints.KEY_TEXT_ANTIALIASING, RenderingHints.VALUE_TEXT_ANTIALIAS_ON);
      smooth.setRenderingHint(RenderingHints.KEY_FRACTIONALMETRICS, RenderingHints.VALUE_FRACTIONALMETRICS_ON);
      return smooth;
   }

}
