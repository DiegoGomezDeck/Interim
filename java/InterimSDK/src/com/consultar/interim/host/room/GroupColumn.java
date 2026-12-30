package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import java.util.ArrayList;
import java.util.List;

public class GroupColumn {

   private ArrayList<AltoGroup> _groups;
   private double               _zoom;
   private double               _left;
   private double               _right;

   private static double moreFor(double width, double widest, double spare) {
      return Math.max(0.0, Math.min(spare, widest - width));
   }

   public GroupColumn(final List<AltoGroup> groups, double zoom) {
      _groups = new ArrayList<>(groups);
      _zoom   = zoom;
      _left   = 0;
      _right  = 0;
      for (final AltoGroup group : _groups) {
         _left  = Math.max(_left, group.left().leastAt(_zoom));
         _right = Math.max(_right, group.right().leastAt(_zoom));
      }
   }

   public final double widen(double spare) {
      double widestLeft  = 0;
      double widestRight = 0;
      for (final AltoGroup group : _groups) {
         widestLeft  = Math.max(widestLeft, group.left().widestAt(_zoom));
         widestRight = Math.max(widestRight, group.right().widestAt(_zoom));
      }
      final double moreLeft  = GroupColumn.moreFor(_left, widestLeft, spare);
      final double moreRight = GroupColumn.moreFor(_right, widestRight, spare - moreLeft);
      _left  += moreLeft;
      _right += moreRight;
      return spare - moreLeft - moreRight;
   }

   public final double width() {
      return _left + _right;
   }

   public final PageRect placeOf(final AltoGroup group, double left, double top) {
      final double before = group.left().within(_left, _zoom);
      return new PageRect(left + _left - before, top, before + group.right().within(_right, _zoom), group.heightAt(_zoom));
   }

   public void dispose() {
   }

}
