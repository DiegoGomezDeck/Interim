package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class PrintedSheets {

   private static final double DOVER_WIDTH  = 1987;
   private static final double MIDDLE       = 124;
   private static final double BOX_TOP      = 144;
   private static final double BOX_WIDTH    = 220;
   private static final double BOX_HEIGHT   = 382;
   private static final double SHEET_TOP    = 262;
   private static final double SHEET_WIDTH  = 200;
   private static final double SHEET_HEIGHT = 262;
   private static final double STEP         = 16;
   private static final double MARK_FOOT    = 126;
   private static final double MARK_WIDTH   = 65;
   private static final double LEAST_MARK   = 17.1;
   private static final double ICON_MARK    = 21;
   private static final double MARK_SHAPE   = 1.3;
   private static final double BEFORE_ICON  = 12;
   private static final double OVER_ICON    = 8;
   private static final double FINGER       = 44;

   private int      _machine;
   private PageRect _mark;
   private boolean  _hasBox;
   private PageRect _box;
   private PageRect _lastSheet;
   private double   _step;

   private PrintedSheets(int machine, final PageRect mark, boolean hasBox, final PageRect box, final PageRect lastSheet, double step) {
      _machine   = machine;
      _mark      = mark;
      _hasBox    = hasBox;
      _box       = box;
      _lastSheet = lastSheet;
      _step      = step;
   }

   private static PageRect withRoomForAFinger(final PageRect rect) {
      final double width  = Math.max(PrintedSheets.FINGER, rect.width());
      final double height = Math.max(PrintedSheets.FINGER, rect.height());
      return new PageRect(rect.midX() - width / 2, rect.midY() - height / 2, width, height);
   }

   public static final int    MOST_PILED = 8;
   public static final double FOLD       = 0.29;
   public static final double DIGITS     = 0.63;

   public static PrintedSheets ofADover(int machine, final PageRect dover) {
      final double   unit      = dover.width() / PrintedSheets.DOVER_WIDTH;
      final double   middle    = dover.minX() + PrintedSheets.MIDDLE * unit;
      final double   width     = Math.max(PrintedSheets.LEAST_MARK, PrintedSheets.MARK_WIDTH * unit);
      final double   height    = width * PrintedSheets.MARK_SHAPE;
      final PageRect mark      = new PageRect(middle - width / 2, dover.minY() + PrintedSheets.MARK_FOOT * unit - height, width, height);
      final PageRect box       = new PageRect(middle - PrintedSheets.BOX_WIDTH / 2 * unit, dover.minY() + PrintedSheets.BOX_TOP * unit,
            PrintedSheets.BOX_WIDTH * unit, PrintedSheets.BOX_HEIGHT * unit);
      final PageRect lastSheet = new PageRect(middle - PrintedSheets.SHEET_WIDTH / 2 * unit, dover.minY() + PrintedSheets.SHEET_TOP * unit,
            PrintedSheets.SHEET_WIDTH * unit, PrintedSheets.SHEET_HEIGHT * unit);
      return new PrintedSheets(machine, mark, true, box, lastSheet, PrintedSheets.STEP * unit);
   }

   public static PrintedSheets ofAnIcon(int machine, final PageRect icon) {
      return new PrintedSheets(machine, new PageRect(icon.minX() - PrintedSheets.BEFORE_ICON, icon.minY() - PrintedSheets.OVER_ICON,
            PrintedSheets.ICON_MARK, PrintedSheets.ICON_MARK * PrintedSheets.MARK_SHAPE), false, icon, icon, 0);
   }

   public final int machine() {
      return _machine;
   }

   public final PageRect mark() {
      return _mark;
   }

   public final boolean hasBox() {
      return _hasBox;
   }

   public final PageRect box() {
      return _box;
   }

   public final List<PageRect> piled(int sheets) {
      ArrayList<PageRect> pile = new ArrayList<>();
      if (_hasBox) {
         for (int above = Math.min(sheets, PrintedSheets.MOST_PILED) - 1; above >= 0; above--) {
            pile.add(new PageRect(_lastSheet.minX(), _lastSheet.minY() - above * _step, _lastSheet.width(), _lastSheet.height()));
         }
      }
      return pile;
   }

   public final PageRect button() {
      final double left = Math.min(_mark.minX(), _box.minX());
      final double top  = Math.min(_mark.minY(), _box.minY());
      return PrintedSheets
            .withRoomForAFinger(new PageRect(left, top, Math.max(_mark.maxX(), _box.maxX()) - left, Math.max(_mark.maxY(), _box.maxY()) - top));
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof PrintedSheets)) {
         return false;
      }
      final PrintedSheets other = (PrintedSheets) object;
      return _machine == other._machine && _mark.equals(other._mark) && _hasBox == other._hasBox && _box.equals(other._box)
            && _lastSheet.equals(other._lastSheet) && _step == other._step;
   }

   @Override
   public int hashCode() {
      int hash = Integer.hashCode(_machine);
      hash = 31 * hash + Objects.hashCode(_mark);
      hash = 31 * hash + Boolean.hashCode(_hasBox);
      hash = 31 * hash + Objects.hashCode(_box);
      hash = 31 * hash + Objects.hashCode(_lastSheet);
      hash = 31 * hash + Double.hashCode(_step + 0.0);
      return hash;
   }

   public void dispose() {
   }

}
