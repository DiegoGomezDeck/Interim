package com.consultar.interim.host.panels;

import com.consultar.interim.shared.SharedConversions;

public class AltoTitleLayout {

   private static final int    MOST_BARS              = 40;
   private static final double LONGEST_THUMBNAIL      = 150;
   private static final double LONGEST_WITH_NO_SPEED  = 220;
   private static final double LONGEST_WITH_TWO_LINES = 350;
   private static final double PADDING                = 10;
   private static final double THUMBNAIL_PADDING      = 4;
   private static final double SPEED_MARGIN           = 5;
   private static final double SPEED_PADDING          = 8;
   private static final double BAR_WIDTH              = 2;
   private static final double BAR_GAP                = 1;
   private static final double BARS_HEIGHT            = 14;
   private static final double FIGURE_GAP             = 6;
   private static final double FIGURE_LENGTH          = 35;
   private static final double ICON_LENGTH            = 44;
   private static final double CARD_ICON_LENGTH       = 20;

   private final PageSize _title;
   private final double   _nameLength;
   private final boolean  _hasBothArrows;

   private double padding() {
      return showsTheIcons() ? AltoTitleLayout.PADDING : AltoTitleLayout.THUMBNAIL_PADDING;
   }

   private double iconsLength() {
      return _hasBothArrows ? 2 * AltoTitleLayout.ICON_LENGTH : AltoTitleLayout.ICON_LENGTH;
   }

   private double speedHeight() {
      return _title.height() - 2 * AltoTitleLayout.SPEED_MARGIN;
   }

   private double barsLength() {
      return Math.max(0.0, bars() * (AltoTitleLayout.BAR_WIDTH + AltoTitleLayout.BAR_GAP) - AltoTitleLayout.BAR_GAP);
   }

   private double speedLength() {
      if (!showsTheSpeed()) {
         return 0;
      }
      return AltoTitleLayout.SPEED_PADDING + (bars() > 0 ? barsLength() + AltoTitleLayout.FIGURE_GAP : 0) + AltoTitleLayout.FIGURE_LENGTH
            + AltoTitleLayout.SPEED_PADDING;
   }

   public AltoTitleLayout(final PageSize title, double nameLength) {
      _title         = title;
      _nameLength    = nameLength;
      _hasBothArrows = false;
   }

   public AltoTitleLayout(final PageSize title, double nameLength, boolean hasBothArrows) {
      _title         = title;
      _nameLength    = nameLength;
      _hasBothArrows = hasBothArrows;
   }

   public final boolean showsTheIcons() {
      return _title.width() > AltoTitleLayout.LONGEST_THUMBNAIL;
   }

   public final boolean showsTheSpeed() {
      return _title.width() > AltoTitleLayout.LONGEST_WITH_NO_SPEED;
   }

   public final int bars() {
      final double withoutBars = AltoTitleLayout.PADDING + _nameLength + AltoTitleLayout.PADDING + AltoTitleLayout.SPEED_PADDING
            + AltoTitleLayout.FIGURE_GAP + AltoTitleLayout.FIGURE_LENGTH + AltoTitleLayout.SPEED_PADDING + iconsLength();
      final double free        = _title.width() - withoutBars;
      return showsTheSpeed()
            ? Math.max(0,
                       Math.min(SharedConversions.truncated((free + AltoTitleLayout.BAR_GAP) / (AltoTitleLayout.BAR_WIDTH + AltoTitleLayout.BAR_GAP)),
                                AltoTitleLayout.MOST_BARS))
            : 0;
   }

   public final PageRect nameFrame() {
      return new PageRect(padding(), 0, Math.max(0.0, speedFrame().minX() - 2 * padding()), _title.height());
   }

   public final int nameLines() {
      return _title.width() > AltoTitleLayout.LONGEST_WITH_TWO_LINES ? 1 : 2;
   }

   public final PageRect linesFrame() {
      final double start = showsTheIcons() ? AltoTitleLayout.CARD_ICON_LENGTH : 0;
      return new PageRect(start, 0, Math.max(0.0, nameFrame().width() - start), _title.height());
   }

   public final PageRect speedFrame() {
      return new PageRect(reduceFrame().minX() - speedLength(), AltoTitleLayout.SPEED_MARGIN, speedLength(), speedHeight());
   }

   public final PageRect barsFrame() {
      return new PageRect(AltoTitleLayout.SPEED_PADDING, (speedHeight() - AltoTitleLayout.BARS_HEIGHT) / 2, barsLength(),
            AltoTitleLayout.BARS_HEIGHT);
   }

   public final PageRect figureFrame() {
      return new PageRect(speedLength() - AltoTitleLayout.SPEED_PADDING - AltoTitleLayout.FIGURE_LENGTH, 0, AltoTitleLayout.FIGURE_LENGTH,
            speedHeight());
   }

   public final PageRect aloneFrame() {
      final double length = showsTheIcons() ? AltoTitleLayout.ICON_LENGTH : 0;
      return new PageRect(_title.width() - length, 0, length, _title.height());
   }

   public final PageRect reduceFrame() {
      final PageRect alone  = aloneFrame();
      final double   length = _hasBothArrows ? alone.width() : 0;
      return new PageRect(alone.minX() - length, 0, length, _title.height());
   }

   public final PageRect borderFrame(double width) {
      return new PageRect(-width, -width, _title.width() + 2 * width, _title.height() + width);
   }

   public void dispose() {
   }

}
