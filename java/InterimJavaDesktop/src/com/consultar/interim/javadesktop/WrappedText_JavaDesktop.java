package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.font.*;
import java.text.*;
import java.util.ArrayList;
import java.util.List;

public class WrappedText_JavaDesktop {

   static final FontRenderContext SMOOTH = new FontRenderContext(null, true, true);

   private static final String ELLIPSIS = "…";

   private final Font         _font;
   private final double       _width;
   private final List<String> _lines = new ArrayList<>();

   public WrappedText_JavaDesktop(final String text, final Font font, final double width, final int mostLines) {
      _font  = font;
      _width = width;
      if (!text.isEmpty() && width > 0) {
         wrap(text, mostLines);
      }
   }

   private void wrap(final String text, final int mostLines) {
      final AttributedString attributed = new AttributedString(text);
      attributed.addAttribute(TextAttribute.FONT, _font);
      final LineBreakMeasurer measurer = new LineBreakMeasurer(attributed.getIterator(), SMOOTH);
      while (measurer.getPosition() < text.length()) {
         final int start = measurer.getPosition();
         if (_lines.size() == mostLines - 1) {
            _lines.add(shortened(text.substring(start)));
            return;
         }
         _lines.add(text.substring(start, start + measurer.nextLayout((float) _width).getCharacterCount()).stripTrailing());
      }
   }

   private boolean fits(final String line) {
      return _font.getStringBounds(line, SMOOTH).getWidth() <= _width;
   }

   private String shortened(final String text) {
      if (fits(text)) {
         return text;
      }
      int end = text.length() - 1;
      while (end > 0 && !fits(text.substring(0, end).stripTrailing() + ELLIPSIS)) {
         end--;
      }
      return text.substring(0, end).stripTrailing() + ELLIPSIS;
   }

   private LineMetrics metrics() {
      return _font.getLineMetrics("", SMOOTH);
   }

   private double lineHeight() {
      return Math.ceil(metrics().getHeight());
   }

   public List<String> lines() {
      return _lines;
   }

   public double height() {
      return _lines.size() * lineHeight();
   }

   public void paint(final Graphics2D graphics, final Color color, final double x, final double y) {
      double baseline = y + metrics().getAscent();
      graphics.setFont(_font);
      graphics.setColor(color);
      for (final String line : _lines) {
         graphics.drawString(line, (float) x, (float) baseline);
         baseline += lineHeight();
      }
   }

}
