package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.geom.*;
import java.util.List;
import java.util.stream.*;
import javax.swing.*;
import com.consultar.interim.host.lobby.*;
import com.consultar.interim.host.panels.*;

public final class LobbyCardPanel_JavaDesktop extends JButton {

   private static final long   serialVersionUID = 1L;
   private static final String NO_SCREENSHOT    = "No screenshot";
   private static final String COMMAND_FOUND    = "Command: ";
   private static final double CORNER           = 10;
   private static final int    MOST_LINES       = 2;
   private static final Font   NAME             = new Font(Font.SANS_SERIF, Font.BOLD, 16);
   private static final Font   TEXT             = new Font(Font.SANS_SERIF, Font.PLAIN, 14);
   private static final Font   TRAITS           = new Font(Font.SANS_SERIF, Font.PLAIN, 12);

   private final transient LobbyCard                  _card;
   private final transient LobbyThumbnail_JavaDesktop _thumbnail;
   private final String                               _traits;
   private String                                     _command = "";
   private transient LobbyCardShape                   _shape   = LobbyCardShape.large(0, 0);

   public LobbyCardPanel_JavaDesktop(final LobbyCard card, final String traits, final PictureLoader_JavaDesktop loader, final Runnable onChoice) {
      _card      = card;
      _thumbnail = new LobbyThumbnail_JavaDesktop(card.screenshot(), loader, this::repaint);
      _traits    = traits;
      setContentAreaFilled(false);
      setBorderPainted(false);
      setFocusPainted(false);
      setCursor(Cursor.getPredefinedCursor(Cursor.HAND_CURSOR));
      getAccessibleContext().setAccessibleName(card.name());
      getAccessibleContext().setAccessibleDescription(card.description());
      addActionListener(event -> onChoice.run());
   }

   public void showCommand(final String command) {
      _command = command.isEmpty() ? "" : COMMAND_FOUND + command;
   }

   public void take(final LobbyCardShape shape) {
      _shape = shape;
   }

   public double bodyHeightIn(final LobbyPage page) {
      final LobbyCardShape shape = page.cardShape(0);
      return Math.ceil(layoutIn(shape).bodyHeight());
   }

   private List<WrappedText_JavaDesktop> textsIn(final LobbyCardShape shape) {
      final String description = shape.showsDescription() ? _card.description() : "";
      return List.of(wrapped(_card.name(), NAME, shape), wrapped(description, TEXT, shape), wrapped(_command, TEXT, shape));
   }

   private WrappedText_JavaDesktop traitsIn(final LobbyCardShape shape) {
      return wrapped(_traits, TRAITS, shape);
   }

   private static WrappedText_JavaDesktop wrapped(final String text, final Font font, final LobbyCardShape shape) {
      return new WrappedText_JavaDesktop(text, font, shape.bodyWidth(), MOST_LINES);
   }

   private LobbyCardLayout layoutIn(final LobbyCardShape shape) {
      return new LobbyCardLayout(shape, textsIn(shape).stream().map(WrappedText_JavaDesktop::height).collect(Collectors.toList()), traitsIn(shape).height());
   }

   private Color borderColor() {
      return getModel().isRollover() || isFocusOwner() ? LobbyPalette_JavaDesktop.ACCENT : LobbyPalette_JavaDesktop.BORDER;
   }

   private static void fill(final Graphics2D graphics, final Color color, final PageRect place) {
      graphics.setColor(color);
      graphics.fill(new Rectangle2D.Double(place.minX(), place.minY(), place.width(), place.height()));
   }

   private void paintScreenshot(final Graphics2D graphics) {
      fill(graphics, _card.hasScreenshot() ? LobbyPalette_JavaDesktop.SURFACE : LobbyPalette_JavaDesktop.HIGH_SURFACE, _shape.thumbnailFrame());
      if (_card.hasScreenshot()) {
         _thumbnail.paint(graphics, _shape);
      }
      else {
         paintNoScreenshot(graphics, _shape.uncoveredThumbnailFrame());
      }
   }

   private static void paintNoScreenshot(final Graphics2D graphics, final PageRect place) {
      final Rectangle2D written = TRAITS.getStringBounds(NO_SCREENSHOT, WrappedText_JavaDesktop.SMOOTH);
      graphics.setFont(TRAITS);
      graphics.setColor(LobbyPalette_JavaDesktop.MUTED);
      graphics.drawString(NO_SCREENSHOT, (float) (place.midX() - (written.getWidth() / 2)), (float) (place.midY() - written.getCenterY()));
   }

   private void paintTexts(final Graphics2D graphics) {
      final LobbyCardLayout               layout = layoutIn(_shape);
      final List<WrappedText_JavaDesktop> texts  = textsIn(_shape);
      for (int text = 0; text < texts.size(); text++) {
         texts.get(text).paint(graphics, LobbyPalette_JavaDesktop.TEXT, layout.textFrame(text).minX(), layout.textFrame(text).minY());
      }
      traitsIn(_shape).paint(graphics, LobbyPalette_JavaDesktop.MUTED, layout.traitsFrame().minX(), layout.traitsFrame().minY());
   }

   @Override
   protected void paintComponent(final Graphics graphics) {
      final Graphics2D card    = SmoothGraphics_JavaDesktop.over(graphics);
      final Graphics2D content = (Graphics2D) card.create();
      content.clip(BoxPainter_JavaDesktop.roundedInside(_shape.thumbnailFrame(), 0, CORNER));
      paintScreenshot(content);
      fill(content, LobbyPalette_JavaDesktop.PANEL, _shape.panelFrame());
      paintTexts(content);
      content.dispose();
      card.setColor(borderColor());
      card.draw(BoxPainter_JavaDesktop.roundedInside(_shape.thumbnailFrame(), 0.5, CORNER));
      card.dispose();
   }

}
