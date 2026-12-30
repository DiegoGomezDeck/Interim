package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;

public class NameSticker {

   private final PageRect _monitor;
   private final double   _unit;

   private double labelHeight() {
      return Math.max(GlobalMembersNameSticker.LABEL_HEIGHT * _unit, GlobalMembersNameSticker.LEAST_LABEL);
   }

   public NameSticker(final PageRect monitor) {
      _monitor = monitor;
      _unit    = monitor.width() / GlobalMembersNameSticker.MONITOR_WIDTH;
   }

   public final PageRect label() {
      return new PageRect(_monitor.minX() + GlobalMembersNameSticker.LABEL_SIDE * _unit,
            _monitor.minY() + GlobalMembersNameSticker.LABEL_BOTTOM * _unit - labelHeight(),
            (GlobalMembersNameSticker.MONITOR_WIDTH - 2 * GlobalMembersNameSticker.LABEL_SIDE) * _unit, labelHeight());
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

   public void dispose() {
   }

}
