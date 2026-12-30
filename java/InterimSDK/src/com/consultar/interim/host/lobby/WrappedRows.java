package com.consultar.interim.host.lobby;

import com.consultar.interim.host.panels.PagePoint;
import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.panels.PageSize;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class WrappedRows {

   private static final double GAP = 6;

   private final double        _width;
   private ArrayList<PageRect> _frames;
   private double              _rowTop;
   private double              _rowHeight;
   private int                 _rowStart;

   private double leftForNext() {
      return _frames.size() == _rowStart ? 0 : _frames.get(_frames.size() - 1).maxX() + WrappedRows.GAP;
   }

   private void place(final PageSize size) {
      if (leftForNext() + size.width() > _width) {
         startRow();
      }
      _frames.add(new PageRect(new PagePoint(leftForNext(), _rowTop), size));
      _rowHeight = Math.max(_rowHeight, size.height());
   }

   private void startRow() {
      centerRow();
      _rowTop    += _rowHeight + WrappedRows.GAP;
      _rowHeight  = 0;
      _rowStart   = _frames.size();
   }

   private void centerRow() {
      for (int index = _rowStart; index < _frames.size(); index++) {
         final PageRect frame = _frames.get(index);
         _frames.set(index, new PageRect(new PagePoint(frame.minX(), _rowTop + (_rowHeight - frame.height()) / 2), frame.size()));
      }
   }

   public WrappedRows(double width, final List<PageSize> sizes) {
      _width     = width;
      _frames    = new ArrayList<>();
      _rowTop    = 0;
      _rowHeight = 0;
      _rowStart  = 0;
      for (final PageSize size : sizes) {
         place(new PageSize(Math.min(size.width(), _width), size.height()));
      }
      centerRow();
   }

   public final PageRect frameOf(int index) {
      return _frames.get(SharedConversions.toIndex(index));
   }

   public final double height() {
      return _rowTop + _rowHeight;
   }

   public void dispose() {
   }

}
