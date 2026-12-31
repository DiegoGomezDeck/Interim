package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.panels.PageSize;
import java.util.ArrayList;
import java.util.List;

public class AltoGroup {

   private SpreadingWidth _left;
   private SpreadingWidth _right;
   private double         _height;
   private double         _foot;

   private AltoGroup(final SpreadingWidth left, final SpreadingWidth right, double height, double foot) {
      _left   = left;
      _right  = right;
      _height = height;
      _foot   = foot;
   }

   public static AltoGroup of(final PageSize alto) {
      return AltoGroup.withFoot(alto, 0);
   }

   public static AltoGroup withFoot(final PageSize size, double foot) {
      return new AltoGroup(SpreadingWidth.none(), SpreadingWidth.fixed(size.width()), size.height(), foot);
   }

   public static AltoGroup withLeft(final SpreadingWidth left, final PageSize alto) {
      return new AltoGroup(left, SpreadingWidth.fixed(alto.width()), alto.height(), 0);
   }

   public static AltoGroup thatSpreads(final PageSize alto, double way, double gap) {
      return new AltoGroup(SpreadingWidth.none(), SpreadingWidth.from(alto.width(), way, gap), alto.height(), 0);
   }

   public static List<AltoGroup> equalTo(final AltoGroup group, int groups) {
      ArrayList<AltoGroup> equal = new ArrayList<>();
      for (int index = 0; index < groups; index++) {
         equal.add(group);
      }
      return equal;
   }

   public static List<AltoGroup> withoutSpreading(final List<AltoGroup> groups) {
      ArrayList<AltoGroup> still = new ArrayList<>();
      for (final AltoGroup group : groups) {
         still.add(new AltoGroup(SpreadingWidth.fixed(group._left.least()), SpreadingWidth.fixed(group._right.least()), group._height, group._foot));
      }
      return still;
   }

   public final SpreadingWidth left() {
      return _left;
   }

   public final SpreadingWidth right() {
      return _right;
   }

   public final PageSize size() {
      return new PageSize(_left.least() + _right.least(), _height);
   }

   public final boolean isLargerThan(final PageSize alto) {
      return size().width() > alto.width() || _height > alto.height();
   }

   public final boolean spreads() {
      return _left.spreads() || _right.spreads();
   }

   public final double heightAt(double zoom) {
      return _height * zoom + _foot;
   }

   public final double foot() {
      return _foot;
   }

   public final double leftOfTheAltoIn(final PageRect group, double zoom) {
      return _left.isNone() ? group.minX() : group.maxX() - _right.leastAt(zoom);
   }

   public void dispose() {
   }

}
