package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.font.*;
import java.awt.geom.*;
import com.consultar.interim.host.panels.*;

public class TitleBarPainter_JavaDesktop {

   private static final Color             BAR          = new Color(0x3A3F4A);
   private static final Color             FOCUSED      = new Color(0x8AB4FF);
   private static final Color             FOCUSED_TEXT = new Color(0x121417);
   private static final Color             GROUND       = new Color(0x121417);
   private static final Color             DANGER       = new Color(0xFF6666);
   private static final FontRenderContext SMOOTH       = new FontRenderContext(null, true, true);
   private static final Font              FIGURE       = new Font(Font.MONOSPACED, Font.PLAIN, 12);
   private static final double            LABEL_SIZE   = 15;
   private static final double            SHORT_SIZE   = 12;
   private static final double            SPEED_CORNER = 12;
   private static final double            ICON_BOX     = 24;
   private static final double            ICON_SIZE    = 18;
   private static final double            CARD_SIZE    = 14;
   private static final float             ICON_LINE    = 2;
   private static final float             DOTS_LINE    = 1;
   private static final float[]           DOTS         = { 1, 2 };
   private static final double            UPWARDS      = -Math.PI / 2;

   public void paint(final Graphics2D graphics, final AltoTitle_JavaDesktop title, final PageRect bar, final boolean isTurned, final boolean isFocused, final boolean isAlone) {
      final Graphics2D along = (Graphics2D) graphics.create();
      if (isTurned) {
         along.translate(bar.minX(), bar.maxY());
         along.rotate(UPWARDS);
         paintAlong(along, title, new PageSize(bar.height(), bar.width()), isFocused, isAlone);
      }
      else {
         along.translate(bar.minX(), bar.minY());
         paintAlong(along, title, new PageSize(bar.width(), bar.height()), isFocused, isAlone);
      }
      along.dispose();
   }

   private static Color inkOf(final boolean isFocused) {
      return isFocused ? FOCUSED_TEXT : Color.WHITE;
   }

   private static Color colorBelowRealTime(final boolean isBelowRealTime) {
      return isBelowRealTime ? DANGER : FOCUSED;
   }

   private static double labelSizeOf(final AltoTitleLayout layout) {
      return layout.nameLines() > 1 ? SHORT_SIZE : LABEL_SIZE;
   }

   private static void paintAlong(final Graphics2D graphics, final AltoTitle_JavaDesktop title, final PageSize size, final boolean isFocused, final boolean isAlone) {
      final AltoTitleLayout fitting = new AltoTitleLayout(size, 0);
      final double          length  = NamePlate_JavaDesktop.widthOf(title.label(), labelSizeOf(fitting)) + fitting.linesFrame().minX();
      final AltoTitleLayout layout  = new AltoTitleLayout(size, length);
      graphics.setColor(isFocused ? FOCUSED : BAR);
      graphics.fill(new Rectangle2D.Double(0, 0, size.width(), size.height()));
      paintTheName(graphics, title, layout, inkOf(isFocused));
      if (layout.showsTheSpeed() && title.isMeasured()) {
         paintTheSpeed(graphics, title, layout);
      }
      if (layout.showsTheIcons()) {
         paintIcon(graphics, isAlone ? RoomIcons_JavaDesktop.ROOM : RoomIcons_JavaDesktop.ALONE, layout.aloneFrame(), ICON_SIZE, inkOf(isFocused));
      }
   }

   private static void paintTheName(final Graphics2D graphics, final AltoTitle_JavaDesktop title, final AltoTitleLayout layout, final Color ink) {
      final PageRect name  = layout.nameFrame();
      final PageRect lines = layout.linesFrame();
      final double   size  = labelSizeOf(layout);
      if (layout.showsTheIcons()) {
         paintIcon(graphics, RoomIcons_JavaDesktop.CARD, new PageRect(name.minX(), name.minY(), lines.minX(), name.height()), CARD_SIZE, ink);
      }
      final String   written = StickerPainter_JavaDesktop.cut(title.label(), size, lines.width());
      final PageRect place   = new PageRect(name.minX() + lines.minX(), name.minY(), NamePlate_JavaDesktop.widthOf(written, size), name.height());
      new NamePlate_JavaDesktop(written).paintIn(graphics, size, ink, place);
   }

   private static void paintTheSpeed(final Graphics2D graphics, final AltoTitle_JavaDesktop title, final AltoTitleLayout layout) {
      final PageRect speed = layout.speedFrame();
      final Graphics2D box = (Graphics2D) graphics.create();
      box.translate(speed.minX(), speed.minY());
      box.setColor(GROUND);
      box.fill(new RoundRectangle2D.Double(0, 0, speed.width(), speed.height(), SPEED_CORNER, SPEED_CORNER));
      paintTheBars(box, title.bars(), layout.barsFrame());
      paintTheFigure(box, title, layout.figureFrame());
      box.dispose();
   }

   private static void paintTheBars(final Graphics2D graphics, final SpeedBars bars, final PageRect frame) {
      final SpeedBarsLayout layout = new SpeedBarsLayout(new PageSize(frame.width(), frame.height()), bars);
      for (int bar = layout.firstBar(); bar < bars.size(); bar++) {
         final PageRect shown = layout.barFrame(bar);
         graphics.setColor(colorBelowRealTime(bars.isBelowRealTime(bar)));
         graphics.fill(new Rectangle2D.Double(frame.minX() + shown.minX(), frame.minY() + shown.minY(), shown.width(), shown.height()));
      }
      final double average = frame.minY() + layout.averageY();
      graphics.setColor(Color.WHITE);
      graphics.setStroke(new BasicStroke(DOTS_LINE, BasicStroke.CAP_BUTT, BasicStroke.JOIN_MITER, 1, DOTS, 0));
      graphics.draw(new Line2D.Double(frame.minX(), average, frame.maxX(), average));
   }

   private static void paintTheFigure(final Graphics2D graphics, final AltoTitle_JavaDesktop title, final PageRect frame) {
      final Rectangle2D written = FIGURE.getStringBounds(title.figure(), SMOOTH);
      graphics.setFont(FIGURE);
      graphics.setColor(colorBelowRealTime(title.isBelowRealTime()));
      graphics.drawString(title.figure(), (float) (frame.maxX() - written.getWidth()), (float) (frame.midY() - written.getCenterY()));
   }

   private static void paintIcon(final Graphics2D graphics, final Shape icon, final PageRect frame, final double size, final Color ink) {
      final Graphics2D drawn = (Graphics2D) graphics.create();
      drawn.translate(frame.midX() - (size / 2), frame.midY() - (size / 2));
      drawn.scale(size / ICON_BOX, size / ICON_BOX);
      drawn.setColor(ink);
      drawn.setStroke(new BasicStroke(ICON_LINE, BasicStroke.CAP_ROUND, BasicStroke.JOIN_ROUND));
      drawn.draw(icon);
      drawn.dispose();
   }

}
