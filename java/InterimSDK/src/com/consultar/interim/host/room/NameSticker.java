package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;

public class NameSticker {

   private final PageRect _monitor;
   private final double   _unit;

   private double labelHeight() {
      return Math.max(GlobalMembersNameSticker.LABEL_HEIGHT * _unit, GlobalMembersNameSticker.LEAST_LABEL);
   }

   private double labelWidth() {
      return hasArrows() ? _monitor.width() - 2 * (iconInset() + iconSize() / 2 + GlobalMembersNameSticker.ICON_GAP)
            : (GlobalMembersNameSticker.MONITOR_WIDTH - 2 * GlobalMembersNameSticker.LABEL_SIDE) * _unit;
   }

   private double iconSize() {
      return Math.max(GlobalMembersNameSticker.LEAST_ICON,
                      Math.min(GlobalMembersNameSticker.ICON_WIDTH * _unit, GlobalMembersNameSticker.LARGEST_ICON));
   }

   private double iconInset() {
      return Math.max(GlobalMembersNameSticker.ICON_INSET * _unit, GlobalMembersNameSticker.FINGER / 2);
   }

   private PageRect iconAt(double middle) {
      return new PageRect(middle - iconSize() / 2, label().midY() - iconSize() / 2, iconSize(), iconSize());
   }

   private PageRect fingerAt(double middle) {
      return new PageRect(middle - GlobalMembersNameSticker.FINGER / 2, place().minY(), GlobalMembersNameSticker.FINGER, place().height());
   }

   public NameSticker(final PageRect monitor) {
      _monitor = monitor;
      _unit    = monitor.width() / GlobalMembersNameSticker.MONITOR_WIDTH;
   }

   public final PageRect label() {
      return new PageRect(_monitor.midX() - labelWidth() / 2, _monitor.minY() + GlobalMembersNameSticker.LABEL_BOTTOM * _unit - labelHeight(),
            labelWidth(), labelHeight());
   }

   public final double textSize() {
      return Math.min(GlobalMembersNameSticker.LARGEST_TEXT,
                      Math.max(GlobalMembersNameSticker.LEAST_TEXT, labelHeight() * GlobalMembersNameSticker.TEXT_IN_LABEL));
   }

   public final PageRect place() {
      final double top = Math.min(_monitor.minY() + GlobalMembersNameSticker.SCREEN_BOTTOM * _unit, label().minY());
      return new PageRect(_monitor.minX(), top, _monitor.width(),
            Math.max(GlobalMembersNameSticker.FINGER, _monitor.minY() + GlobalMembersNameSticker.MONITOR_HEIGHT * _unit - top));
   }

   public final boolean hasArrows() {
      return _monitor.width() >= GlobalMembersNameSticker.LEAST_ARROWS;
   }

   public final PageRect enlargeIcon() {
      return iconAt(_monitor.maxX() - iconInset());
   }

   public final PageRect enlargePlace() {
      return fingerAt(_monitor.maxX() - iconInset());
   }

   public final PageRect reduceIcon() {
      return iconAt(_monitor.minX() + iconInset());
   }

   public final PageRect reducePlace() {
      return fingerAt(_monitor.minX() + iconInset());
   }

   public void dispose() {
   }

}
