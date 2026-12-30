package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.panels.PageSize;
import java.util.ArrayList;
import java.util.List;

public class ScreenRows {

   private int _screens;
   private int _rows;

   private int screensIn(int row) {
      return _screens / _rows + (row < _screens % _rows ? 1 : 0);
   }

   private static double gapAmong(double length, double titledLength, int screens) {
      return (length - screens * titledLength) / (screens + 1);
   }

   public ScreenRows(int screens, int rows) {
      _screens = screens;
      _rows    = rows;
   }

   public static List<ScreenRows> of(int screens) {
      ArrayList<ScreenRows> arrangements = new ArrayList<>();
      for (int rows = 1; rows <= screens; rows++) {
         arrangements.add(new ScreenRows(screens, rows));
      }
      return arrangements;
   }

   public final int rows() {
      return _rows;
   }

   public final int widest() {
      return screensIn(0);
   }

   public final double zoomIn(final AltoPage area, final TitlePlace titles, final RowLanes lanes) {
      final double width  = area.rect().width() - (widest() + 1) * titles.gapBeside() - widest() * lanes.beside();
      final double height = area.rect().height() - (_rows + 1) * titles.gapAbove() - _rows * lanes.height();
      return Math.min(width / (widest() * area.alto().width()), height / (_rows * area.alto().height()));
   }

   public final List<PageRect> spreadIn(final AltoPage area, double zoom, final TitlePlace titles, final RowLanes lanes) {
      final PageSize      screen    = area.screenAt(zoom);
      final PageSize      titled    = new PageSize(titles.spaceBeside() + screen.width() + lanes.beside(),
            lanes.above() + titles.spaceAbove() + screen.height() + lanes.below());
      final double        gapOfRows = ScreenRows.gapAmong(area.rect().height(), titled.height(), _rows);
      ArrayList<PageRect> frames    = new ArrayList<>();
      for (int row = 0; row < _rows; row++) {
         final double gap = ScreenRows.gapAmong(area.rect().width(), titled.width(), screensIn(row));
         final double top = area.rect().minY() + gapOfRows + row * (titled.height() + gapOfRows) + lanes.above() + titles.spaceAbove();
         for (int column = 0; column < screensIn(row); column++) {
            final double left = area.rect().minX() + gap + column * (titled.width() + gap) + titles.spaceBeside();
            frames.add(area.placed(left, top, zoom));
         }
      }
      return frames;
   }

   public void dispose() {
   }

}
