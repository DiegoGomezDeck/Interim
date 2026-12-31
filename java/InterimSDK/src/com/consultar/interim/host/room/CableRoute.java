package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import java.util.ArrayList;
import java.util.List;

public class CableRoute {

   private final ArrayList<PageRect> _rows;
   private final PageRect            _around;
   private final boolean             _isJoinedFirstAtTheLeft;

   private int last() {
      return _rows.size() - 1;
   }

   private boolean isJoinedAtTheLeft(int upper) {
      return (upper % 2 == 0) == _isJoinedFirstAtTheLeft;
   }

   private boolean isJoined(int row, boolean atTheLeft) {
      final boolean isJoinedAbove = row > 0 && isJoinedAtTheLeft(row - 1) == atTheLeft;
      final boolean isJoinedBelow = row < last() && isJoinedAtTheLeft(row) == atTheLeft;
      return isJoinedAbove || isJoinedBelow;
   }

   private PageRect along(int row) {
      final PageRect free = _rows.get(row);
      final double   from = isJoined(row, true) ? _around.minX() : free.minX();
      final double   to   = isJoined(row, false) ? _around.maxX() : free.maxX();
      return new PageRect(from, free.minY(), to - from, free.height());
   }

   private PageRect downFrom(int upper) {
      final double thickness = _rows.get(upper).height();
      final double left      = isJoinedAtTheLeft(upper) ? _around.minX() : _around.maxX() - thickness;
      return new PageRect(left, _rows.get(upper).minY(), thickness, _rows.get(upper + 1).maxY() - _rows.get(upper).minY());
   }

   public CableRoute(final List<PageRect> rows, final PageRect around, boolean isJoinedFirstAtTheLeft) {
      _rows                   = new ArrayList<>(rows);
      _around                 = around;
      _isJoinedFirstAtTheLeft = isJoinedFirstAtTheLeft;
   }

   public final List<PageRect> pieces() {
      ArrayList<PageRect> pieces = new ArrayList<>();
      for (int row = 0; row < _rows.size(); row++) {
         pieces.add(along(row));
      }
      for (int upper = 0; upper + 1 < _rows.size(); upper++) {
         pieces.add(downFrom(upper));
      }
      return pieces;
   }

   public final List<PageRect> terminators(double side) {
      ArrayList<PageRect> terminators = new ArrayList<>();
      for (int row = 0; row < _rows.size(); row++) {
         final PageRect cable = along(row);
         final double   top   = cable.midY() - side / 2;
         if (!isJoined(row, true)) {
            terminators.add(new PageRect(cable.minX(), top, side, side));
         }
         if (!isJoined(row, false)) {
            terminators.add(new PageRect(cable.maxX() - side, top, side, side));
         }
      }
      return terminators;
   }

   public void dispose() {
   }

}
